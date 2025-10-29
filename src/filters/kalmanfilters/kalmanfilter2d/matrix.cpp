/***
 * Warthog Robotics
 * University of Sao Paulo (USP) at Sao Carlos
 * http://www.warthog.sc.usp.br/
 *
 * This file is part of WREye project.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 ***/

#include "matrix.h"

Matrix::Matrix(unsigned lines, unsigned columns) {
  _lines = lines;
  _columns = columns;

  // Create matrix
  _matrix = NULL;
  allocate();
  initialize();
}

Matrix::Matrix(const Matrix &M) {
  _lines = M.lines();
  _columns = M.columns();

  // Create matrix by copy
  _matrix = NULL;
  allocate();
  copyFrom(M);
}

Matrix::~Matrix() { deallocate(); }

void Matrix::allocate() {
  if (_lines != 0 && _columns != 0) {
    _matrix = new float *[_lines];
    for (unsigned i = 0; i < _lines; i++)
      _matrix[i] = new float[_columns];
  }
}

void Matrix::deallocate() {
  if (_matrix != NULL) {
    for (unsigned i = 0; i < _lines; i++)
      delete[] _matrix[i];
    delete[] _matrix;
    _matrix = NULL;
  }
}

void Matrix::initialize() {
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      _matrix[i][j] = 0;
}

void Matrix::setSize(unsigned lines, unsigned columns) {
  deallocate();

  _lines = lines;
  _columns = columns;
  allocate();

  initialize();
}

float Matrix::get(unsigned i, unsigned j) const {
  assert(i < _lines && j < _columns);

  return _matrix[i][j];
}

void Matrix::set(unsigned i, unsigned j, float value) {
  assert(i < _lines && j < _columns);

  _matrix[i][j] = value;
}

void Matrix::copyFrom(const Matrix &M) {
  assert(_lines == M.lines() && _columns == M.columns());

  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      _matrix[i][j] = M.get(i, j);
}

void Matrix::print() {
  for (unsigned i = 0; i < _lines; i++) {
    for (unsigned j = 0; j < _columns; j++)
      std::cout << _matrix[i][j] << " ";
    std::cout << "\n";
  }
}

Matrix Matrix::identity(unsigned size) { return diag(size, 1); }

Matrix Matrix::diag(unsigned size, float diagValue) {
  Matrix M(size, size);
  for (unsigned i = 0; i < size; i++)
    M.set(i, i, diagValue);
  return M;
}

Matrix Matrix::transposed() const {
  Matrix temp(_columns, _lines);
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      temp.set(j, i, _matrix[i][j]);
  return temp;
}

void Matrix::swapRows(unsigned row1, unsigned row2) {
  for (unsigned j = 0; j < _columns; j++) {
    std::swap(_matrix[row1][j], _matrix[row2][j]);
  }
}

std::optional<Matrix> Matrix::inverse() const {
  // check if matrix is square
  if (_lines != _columns) {
    return std::nullopt;
  }

  unsigned matrixSize = _lines;
  Matrix augmented(matrixSize, 2 * matrixSize);
  for (unsigned i = 0; i < matrixSize; i++) {
    for (unsigned j = 0; j < matrixSize; j++) {
      augmented.set(i, j, this->get(i, j));
      augmented.set(i, j + matrixSize, ((i == j) ? 1.0 : 0.0));
      // the augmented matrix a matrix that is the copy of the original matrix
      // at rows (0...matrixSize-1) and columns (0...matrixSize-1) and the
      // elements at rows (0...matrixSize-1) and columns
      // (matrizSize...2*matrixSize-1) are the identity matrix elements
    }
  }

  for (unsigned i = 0; i < matrixSize; i++) {
    unsigned pivotRow = i;
    for (int k = i + 1; k < matrixSize; k++) {
      if (std::abs(augmented.get(k, i)) >
          std::abs(augmented.get(pivotRow, i))) {
        // find the max value of the matrix on column i
        pivotRow = k;
      }
    }

    if (pivotRow != i) { // swap rows
      augmented.swapRows(pivotRow, i);
    }

    if (std::abs(augmented.get(i, i)) == 0) {
      // matrix is not invertible
      return std::nullopt;
    }

    float pivot = augmented.get(i, i);
    for (int j = 0; j < 2 * matrixSize; j++) {
      augmented.set(i, j, augmented.get(i, j) / pivot);
    }

    // calculate multiplication factor and update all rows elements
    for (unsigned k = 0; k < matrixSize; k++) {

      if (k != i) {
        float multFactor = augmented.get(k, i);
        for (unsigned j = 0; j < 2 * matrixSize; j++) {
          augmented.set(k, j,
                        augmented.get(k, j) - multFactor * augmented.get(i, j));
        }
      }
    }
  }

  Matrix inverted(_lines, _columns);
  for (unsigned i = 0; i < matrixSize; i++) {
    for (unsigned j = matrixSize; j < 2 * matrixSize; j++) {
      inverted.set(i, j - matrixSize, augmented.get(i, j));
    }
  }

  return inverted;
}

void Matrix::operator=(const Matrix &M) {
  deallocate();

  _lines = M._lines;
  _columns = M._columns;
  allocate();

  copyFrom(M);
}

Matrix Matrix::operator+(const Matrix &M) const {
  assert(_lines == M.lines() && _columns == M.columns());

  Matrix temp(_lines, _columns);
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      temp.set(i, j, _matrix[i][j] + M.get(i, j));

  return temp;
}

Matrix Matrix::operator-(const Matrix &M) const {
  assert(_lines == M.lines() && _columns == M.columns());

  Matrix temp(_lines, _columns);
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      temp.set(i, j, _matrix[i][j] - M.get(i, j));

  return temp;
}

Matrix Matrix::operator+(float k) const {
  Matrix temp(_lines, _columns);
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      temp.set(i, j, _matrix[i][j] + k);

  return temp;
}

Matrix Matrix::operator-(float k) const { return (*this) + (-k); }

Matrix Matrix::operator*(const Matrix &M) const {
  assert(_columns == M.lines());

  Matrix temp(_lines, M.columns());
  for (unsigned i = 0; i < _lines; i++) {
    for (unsigned j = 0; j < M.columns(); j++) {
      temp.set(i, j, 0);
      for (unsigned k = 0; k < M.lines(); k++)
        temp.set(i, j, temp.get(i, j) + _matrix[i][k] * M.get(k, j));
    }
  }

  return temp;
}

Matrix Matrix::operator*(float k) const {
  Matrix temp(_lines, _columns);
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      temp.set(i, j, _matrix[i][j] * k);

  return temp;
}

void Matrix::operator+=(const Matrix &M) {
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      _matrix[i][j] += M.get(i, j);
}

void Matrix::operator+=(float k) {
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      _matrix[i][j] += k;
}

void Matrix::operator-=(const Matrix &M) {
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      _matrix[i][j] -= M.get(i, j);
}

void Matrix::operator-=(float k) {
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      _matrix[i][j] -= k;
}

void Matrix::operator*=(float k) {
  for (unsigned i = 0; i < _lines; i++)
    for (unsigned j = 0; j < _columns; j++)
      _matrix[i][j] *= k;
}
