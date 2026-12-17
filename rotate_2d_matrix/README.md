# Rotate 2D Matrix

Given an `n` x `n` 2D matrix, rotate it 90 degrees clockwise, in-place.

## File

| File | Description |
| ---- | ----------- |
| `0-rotate_2d_matrix.py` | `rotate_2d_matrix(matrix)`: rotates the matrix in-place |

## Approach

1. Transpose the matrix (swap `matrix[i][j]` and `matrix[j][i]`).
2. Reverse each row.

Time complexity: O(n²) — Extra space: O(1).

## Usage

```
$ ./main_0.py
[[7, 4, 1], [8, 5, 2], [9, 6, 3]]
```
