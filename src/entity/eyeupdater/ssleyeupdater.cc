#include "ssleyeupdater.hh"

#include <WREye/entity/eyeclient/eyeclient.hh>
#include <WREye/object/wrobjects.hh>
#include <iostream>

SSLEyeUpdater::SSLEyeUpdater(SSLEyeClient *eyeClient, FieldAreas::FieldArea fieldLimit, bool enableLossFilter, bool enableKalmanFilter, bool enableNoiseFilter,  bool debugDetection, bool debugGeometry, bool writeLogs)
    : EyeUpdater(fieldLimit, enableLossFilter, enableKalmanFilter, enableNoiseFilter, debugDetection, debugGeometry, writeLogs) {
    _eyeClient = eyeClient;
}

void SSLEyeUpdater::loop() {

    // Detection data
    if(_eyeClient->hasDetectionUpdate()) {

        // Request data to EyeClient
        QList<SSL_DetectionFrame> detectionFrames = _eyeClient->getDetectionData();

        // Process
        processDetectionData(detectionFrames);

        // Release update
        if(_newDetectionUpdates.available()==0)
            _newDetectionUpdates.release();
    }

    // Geometry data
    if(_eyeClient->hasGeometryUpdate()) {

        // Request data to EyeClient
        SSL_GeometryData geometryData = _eyeClient->getGeometryData();

        // Process
        processGeometryData(geometryData);

        // Release update
        if(_newGeometryUpdates.available()==0)
            _newGeometryUpdates.release();
    }
}

SSL_GeometryFieldSize SSLEyeUpdater::getFieldGeometry() const{
    return _eyeClient->getGeometryData().field();
}

void SSLEyeUpdater::processDetectionData(const QList<SSL_DetectionFrame> &detectionFrames) {

    // Parse camera data
    QList<std::pair<int,SSL_DetectionBall> > balls = parseCamerasBalls(detectionFrames);
    QHash<int,std::pair<int,SSL_DetectionRobot> > robots = parseCamerasRobots(detectionFrames);

    // Process data
    processBalls(balls);
    processRobots(robots);
}

QList<std::pair<int,SSL_DetectionBall> > SSLEyeUpdater::parseCamerasBalls(const QList<SSL_DetectionFrame> &detectionFrames) const {
    QList<std::pair<int,SSL_DetectionBall> > retn;

    // Run on detection frames
    QList<SSL_DetectionFrame>::const_iterator it;
    for(it=detectionFrames.constBegin(); it!=detectionFrames.constEnd(); it++) {
        SSL_DetectionFrame frame = *it;

        // Add to retn list
        for(int i=0; i<frame.balls_size(); i++)
            retn.append(std::make_pair(frame.camera_id(), frame.balls(i)));

    }

    return retn;
}

QHash<int,std::pair<int,SSL_DetectionRobot> > SSLEyeUpdater::parseCamerasRobots(const QList<SSL_DetectionFrame> &detectionFrames) const {
    QHash<int,std::pair<int,SSL_DetectionRobot> > retn;

    // Run on detection frames
    QList<SSL_DetectionFrame>::const_iterator it;
    for(it=detectionFrames.constBegin(); it!=detectionFrames.constEnd(); it++) {
        SSL_DetectionFrame frame = *it;

        // Add yellow to retn list
        for(int i=0; i<frame.robots_yellow_size(); i++)
            retn.insertMulti(Colors::YELLOW, std::make_pair(frame.camera_id(), frame.robots_yellow(i)));

        // Add blue to retn list
        for(int i=0; i<frame.robots_blue_size(); i++)
            retn.insertMulti(Colors::BLUE, std::make_pair(frame.camera_id(), frame.robots_blue(i)));

    }

    return retn;
}


void SSLEyeUpdater::processBalls(const QList<std::pair<int,SSL_DetectionBall> > &balls) {

    // Reset multi object filtering
    _multiFilterBall->reset();

    // Add objects to multi object filtering
    QList<std::pair<int,SSL_DetectionBall> >::const_iterator it;
    for(it=balls.constBegin(); it!=balls.constEnd(); it++) {
        const int camId = it->first;
        const SSL_DetectionBall ball = it->second;

        float realX = ball.x()*MM2METER;
        float realY = ball.y()*MM2METER;

        // Field area limit
        if(FieldAreas::hasArea(_fieldLimit, FieldAreas::Q1)==false) {
            if(realX>-0.10 && realY>-0.10)
                continue;
        }
        if(FieldAreas::hasArea(_fieldLimit, FieldAreas::Q2)==false) {
            if(realX<0.10 && realY>-0.10)
                continue;
        }
        if(FieldAreas::hasArea(_fieldLimit, FieldAreas::Q3)==false) {
            if(realX<0.10 && realY<0.10)
                continue;
        }
        if(FieldAreas::hasArea(_fieldLimit, FieldAreas::Q4)==false) {
            if(realX>-0.10 && realY<0.10)
                continue;
        }

        // Confidence
        if(ball.has_confidence()==false)
            continue;

        // Add to multi robot filtering
        Position pos(ball.has_x()&&ball.has_y(), realX, realY, 0.0);
        _multiFilterBall->addObject(camId, ball.confidence(), pos);
    }

    // Get return from multi object filtering
    QList<MultiObject*> multiFiltered = _multiFilterBall->getFiltered();

    // Update object
    if(multiFiltered.empty())
        _objBall->update(0.0, Position(false,0,0,0));
    else {

        // Update all list
        for(int i=0; i<multiFiltered.size(); i++) {
            MultiObject *object = multiFiltered.at(i);
            _objBall->update(object->confidence(), object->position());
        }
    }
}

void SSLEyeUpdater::processRobots(const QHash<int,std::pair<int,SSL_DetectionRobot> > &robots) {

    // Start tracker for unkwnown id robots
    _robotTracker.startAssociations();

    // Check both yellow and blue
    for(int color=Colors::YELLOW; color<=Colors::BLUE; color++) {
        QList<std::pair<int,SSL_DetectionRobot> > colorRobots = robots.values(color);

        // Check robots without id
        for(int i=0; i<colorRobots.size(); i++) {
            SSL_DetectionRobot &robot = colorRobots[i].second;

            if(robot.has_robot_id()==false) {
                Position robotPos(true, robot.x()*MM2METER, robot.y()*MM2METER, 0.0);
                robot.set_robot_id(_robotTracker.getId(robotPos, (Colors::Color)color));
            }
        }

        // Check all robot ids
        for(unsigned id=0; id<MAX_ROBOTS; id++) {

            // Reset multi object filtering
            _multiFilterRobots.value(color).value(id)->reset();

            // Run on colorRobots
            QList<std::pair<int,SSL_DetectionRobot> >::iterator it;
            for(it=colorRobots.begin(); it!=colorRobots.end(); it++) {
                const int camId = it->first;
                const SSL_DetectionRobot robot = it->second;

                // Discard robots with wrong id
                if(robot.robot_id()!=id)
                    continue;

                float realX = robot.x()*MM2METER;
                float realY = robot.y()*MM2METER;

                // Field area limit
                if(FieldAreas::hasArea(_fieldLimit, FieldAreas::Q1)==false) {
                    if(realX>-0.10 && realY>-0.10)
                        continue;
                }
                if(FieldAreas::hasArea(_fieldLimit, FieldAreas::Q2)==false) {
                    if(realX<0.10 && realY>-0.10)
                        continue;
                }
                if(FieldAreas::hasArea(_fieldLimit, FieldAreas::Q3)==false) {
                    if(realX<0.10 && realY<0.10)
                        continue;
                }
                if(FieldAreas::hasArea(_fieldLimit, FieldAreas::Q4)==false) {
                    if(realX>-0.10 && realY<0.10)
                        continue;
                }

                // Confidence
                if(robot.has_confidence()==false)
                    continue;

                // Add to multi robot filtering
                Position pos(robot.has_x()&&robot.has_y(), realX, realY, 0.0);
                Angle ori(robot.has_orientation(), robot.orientation());
                _multiFilterRobots.value(color).value(id)->addObject(camId, robot.confidence(), pos, ori);

            }

            // Get return from multi object filtering
            QList<MultiObject*> multiFiltered = _multiFilterRobots.value(color).value(id)->getFiltered();

            // Update object
            if(multiFiltered.empty())
                _objRobots.value(color).value(id)->update(0.0, Position(false,0,0,0), Angle(false,0));
            else {

                // Update all list
                for(int i=0; i<multiFiltered.size(); i++) {
                    MultiObject *object = multiFiltered.at(i);
                    _objRobots.value(color).value(id)->update(object->confidence(), object->position(), object->orientation());
                }
            }

        }
    }

    // End tracker
    _robotTracker.endAssociations();
}

void SSLEyeUpdater::processGeometryData(const SSL_GeometryData &geometryData) {

    // Get field data
    const SSL_GeometryFieldSize &field = geometryData.field();

    // Calc centerRadius and areaRadius
    float centerRadius = 0.0;
    float areaRadius = 0.0;
    for(int i=0; i<field.field_arcs_size(); i++) {
        const SSL_FieldCicularArc arc = field.field_arcs(i);
        if(arc.name()=="CenterCircle") // SSL/VSS
            centerRadius = arc.radius() + arc.thickness()/2;
        if(arc.name()=="LeftFieldLeftPenaltyArc") // SSL only
            areaRadius = arc.radius() + arc.thickness()/2;
    }

    // Calc areaWidth and areaStretch
    float areaWidth = 0.0;
    float areaStretch = 0.0;
    for(int i=0; i<field.field_lines_size(); i++) {
        const SSL_FieldLineSegment line = field.field_lines(i);

        // Defense width
        if(line.name()=="RightPenaltyStretch") { // SSL/VSS
            areaWidth = field.field_length()/2 - line.p1().x() - line.thickness()/2;
            areaStretch = 2*fabs(line.p1().y());
            break;
        }
    }

    // Calc goalDepth and areaLength
    float goalDepth = field.goal_depth();
    float areaLength = areaStretch + 2*areaRadius; // SSL/VSS

    // Update to system
    _sensor->setFieldCenter(Position(true, 0.0, 0.0, 0.0));
    _sensor->setFieldTopRightCorner(Position(true, (field.field_length()/2.0)*MM2METER, (field.field_width()/2.0)*MM2METER, 0.0));
    _sensor->setFieldTopLeftCorner(Position(true, (-field.field_length()/2.0)*MM2METER, (field.field_width()/2.0)*MM2METER, 0.0));
    _sensor->setFieldBottomLeftCorner(Position(true, (-field.field_length()/2.0)*MM2METER, (-field.field_width()/2.0)*MM2METER, 0.0));
    _sensor->setFieldBottomRightCorner(Position(true, (field.field_length()/2.0)*MM2METER, (-field.field_width()/2.0)*MM2METER, 0.0));
    _sensor->setRightPenaltyMark(Position(true, (field.field_length()/2.0 - areaRadius)*MM2METER, 0.0, 0.0));
    _sensor->setLeftPenaltyMark(Position(true, (-field.field_length()/2.0 + areaRadius)*MM2METER, 0.0, 0.0));
    _sensor->setLeftGoalPosts(Position(true, (-field.field_length()/2.0)*MM2METER, (-field.goal_width()/2.0)*MM2METER, 0.0), Position(true, (-field.field_length()/2.0)*MM2METER, (field.goal_width()/2.0)*MM2METER, 0.0));
    _sensor->setRightGoalPosts(Position(true, (field.field_length()/2.0)*MM2METER, (field.goal_width()/2.0)*MM2METER, 0.0), Position(true, (field.field_length()/2.0)*MM2METER, (-field.goal_width()/2.0)*MM2METER, 0.0));
    _sensor->setFieldCenterRadius(centerRadius*MM2METER);
    _sensor->setGoalArea(areaLength*MM2METER, areaWidth*MM2METER, areaRadius*MM2METER);
    _sensor->setGoalDepth(goalDepth*MM2METER);

    if(_debugGeometry) {
        printf("[Geometry Data]\n");
        printf("Field Dimensions:\n");
        printf("  -field_length=%d (mm)\n",field.field_length());
        printf("  -field_width=%d (mm)\n",field.field_width());
        printf("  -boundary_width=%d (mm)\n",field.boundary_width());
        printf("  -goal_width=%d (mm)\n",field.goal_width());
        printf("  -goal_depth=%d (mm)\n",field.goal_depth());
    }
}
