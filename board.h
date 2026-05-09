// ========================= Board.h =========================

#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <vector>
#include "cell.h"
#include "part.h"

using namespace std;


class Board {

private:

    int rows;
    int cols;

    vector<vector<Cell>> grid;

public:

    // constructor
    Board() {

        rows = 0;

        cols = 0;
    }

    Board(int rows, int cols) {

        this->rows = rows;

        this->cols = cols;

        grid.resize(
            rows,
            vector<Cell>(cols)
        );
    }

    // check inside board
    bool isInside(
        int row,
        int col
    ) const {

        return (
            row >= 0 &&
            row < rows &&
            col >= 0 &&
            col < cols
        );
    }

    // can place part
    bool canPlace(
        const Part& part,
        int row,
        int col
    ) const {

        vector<Position> cells =
            part.getOccupiedCells();

        for(const Position& p : cells) {

            int r = row + p.row;

            int c = col + p.col;

            // out of bound
            if(!isInside(r, c)) {

                return false;
            }

            // blocked
            if(grid[r][c].blocked) {

                return false;
            }

            // occupied
            if(grid[r][c].occupied) {

                return false;
            }

            // locked
            if(grid[r][c].locked) {

                return false;
            }
        }

        return true;
    }

    // place part
    bool placePart(
        Part& part,
        int row,
        int col
    ) {

        if(!canPlace(part, row, col)) {

            cout
                << "Cannot place part."
                << endl;

            return false;
        }

        vector<Position> cells =
            part.getOccupiedCells();

        for(const Position& p : cells) {

            int r = row + p.row;

            int c = col + p.col;

            grid[r][c].occupied = true;

            grid[r][c].partID =
                part.getID();

            grid[r][c].color =
                part.getColor();
        }

        part.setPosition(row, col);

        part.setPlaced(true);

        return true;
    }

    // remove part
    void removePart(Part& part) {

        if(!part.isPlaced()) {

            return;
        }

        vector<Position> cells =
            part.getOccupiedCells();

        int baseRow =
            part.getBoardRow();

        int baseCol =
            part.getBoardCol();

        for(const Position& p : cells) {

            int r = baseRow + p.row;

            int c = baseCol + p.col;

            grid[r][c].occupied = false;

            grid[r][c].partID = -1;

            grid[r][c].color = -1;
        }

        part.setPlaced(false);

        part.setPosition(-1, -1);
    }

    // print board
    void printBoard() const {

        for(int i = 0; i < rows; i++) {

            for(int j = 0; j < cols; j++) {

                // blocked
                if(grid[i][j].blocked) {

                    cout << "X ";
                }

                // locked
                else if(grid[i][j].locked) {

                    cout << "= ";
                }

                // occupied
                else if(grid[i][j].occupied) {

                    cout
                        << grid[i][j].partID
                        << " ";
                }

                // empty
                else {

                    cout << "_ ";
                }
            }

            cout << endl;
        }
    }

    // set blocked cell
    void setBlocked(
        int row,
        int col
    ) {

        if(isInside(row, col)) {

            grid[row][col].blocked = true;
        }
    }

    // set locked cell
    void setLocked(
        int row,
        int col,
        int color
    ) {

        if(isInside(row, col)) {

            grid[row][col].locked = true;

            grid[row][col].occupied = true;

            grid[row][col].color = color;
        }
    }
};

#endif