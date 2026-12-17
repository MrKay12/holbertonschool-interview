#!/usr/bin/python3
"""Module that rotates an n x n 2D matrix 90 degrees clockwise."""


def rotate_2d_matrix(matrix):
    """Rotate an n x n 2D matrix 90 degrees clockwise, in-place.

    The matrix is first transposed, then each row is reversed.

    Args:
        matrix (list of lists): square matrix to rotate.
    """
    n = len(matrix)
    for i in range(n):
        for j in range(i + 1, n):
            matrix[i][j], matrix[j][i] = matrix[j][i], matrix[i][j]
    for row in matrix:
        row.reverse()
