// ========================= Part.h =========================

#ifndef PART_H
#define PART_H

#include <iostream>
#include <vector>
#include "position.h"
using namespace std;


class Part {

private:

    int id;

    int color;

    int rows;
    int cols;

    vector<vector<int>> shape;

    int boardRow;
    int boardCol;

    bool placed;

public:

    // constructor
    Part() {

        id = -1;

        color = -1;

        rows = 0;
        cols = 0;

        boardRow = -1;
        boardCol = -1;

        placed = false;
    }

    Part(
        int id,
        int color,
        int rows,
        int cols,
        vector<vector<int>> shape
    ) {

        this->id = id;

        this->color = color;

        this->rows = rows;
        this->cols = cols;

        this->shape = shape;

        boardRow = -1;
        boardCol = -1;

        placed = false;
    }

    // getters
    int getID() const {
        return id;
    }

    int getColor() const {
        return color;
    }

    int getRows() const {
        return rows;
    }

    int getCols() const {
        return cols;
    }

    int getBoardRow() const {
        return boardRow;
    }

    int getBoardCol() const {
        return boardCol;
    }

    bool isPlaced() const {
        return placed;
    }

    vector<vector<int>> getShape() const {
        return shape;
    }

    // setters
    void setPosition(int row, int col) {

        boardRow = row;

        boardCol = col;
    }

    void setPlaced(bool value) {

        placed = value;
    }

    // rotate 90 degree clockwise
    void rotate() {

        vector<vector<int>> rotated(
            cols,
            vector<int>(rows)
        );

        for(int i = 0; i < rows; i++) {

            for(int j = 0; j < cols; j++) {

                rotated[j][rows - 1 - i]
                    = shape[i][j];
            }
        }

        shape = rotated;

        int temp = rows;

        rows = cols;

        cols = temp;
    }

    // occupied cells
    vector<Position> getOccupiedCells() const {

        vector<Position> result;

        for(int i = 0; i < rows; i++) {

            for(int j = 0; j < cols; j++) {

                if(shape[i][j] == 1) {

                    result.push_back(
                        Position(i, j)
                    );
                }
            }
        }

        return result;
    }

    // print part
    void print() const {

        cout << "Part ID: "
             << id
             << endl;

        for(int i = 0; i < rows; i++) {

            for(int j = 0; j < cols; j++) {

                cout
                    << shape[i][j]
                    << " ";
            }

            cout << endl;
        }
    }
};

#endif