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

    
    vector<vector<int>> rowReqs;  // rowReqs[color][row] = required count
    vector<vector<int>> colReqs;  // colReqs[color][col] = required count
    int numColors;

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
    void setRequirements(
        vector<vector<int>> rReqs,
        vector<vector<int>> cReqs,
        int colors
    ) {
        rowReqs = rReqs;
        colReqs = cReqs;
        numColors = colors;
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

        // count how many cells of each color are currently filled per row/col
        vector<vector<int>> rowCount(numColors, vector<int>(rows, 0));
        vector<vector<int>> colCount(numColors, vector<int>(cols, 0));
    
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                int c = grid[i][j].color;
                if(c >= 0) {
                    rowCount[c][i]++;
                    colCount[c][j]++;
                }
            }
        }
    
        // print col requirements on top
        // one line per color
        for(int color = 0; color < numColors; color++) {
            cout << "     ";  // indent to align with board
            for(int j = 0; j < cols; j++) {
                int remaining = colReqs[color][j] - colCount[color][j];
                cout << "c" << color << ":" << remaining << " ";
            }
            cout << endl;
        }
    
        cout << "     ";
        for(int j = 0; j < cols; j++) cout << "---- ";
        cout << endl;
    
        // print each board row + row requirements on the right
        for(int i = 0; i < rows; i++) {
    
            // board cells
            cout << "  ";
            for(int j = 0; j < cols; j++) {
                if(grid[i][j].blocked)       cout << "  X  ";
                else if(grid[i][j].locked)   cout << "  =  ";
                else if(grid[i][j].occupied) cout << "  " << grid[i][j].partID << "  ";
                else                         cout << "  _  ";
            }
    
            // row requirements on the right
            cout << " |";
            for(int color = 0; color < numColors; color++) {
                int remaining = rowReqs[color][i] - rowCount[color][i];
                cout << " c" << color << ":" << remaining;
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

    bool checkWin() const {

        // count each color per row and col
        vector<vector<int>> rowCount(
            numColors, vector<int>(rows, 0)
        );
        vector<vector<int>> colCount(
            numColors, vector<int>(cols, 0)
        );
    
        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                int c = grid[i][j].color;
                if(c >= 0) {
                    rowCount[c][i]++;
                    colCount[c][j]++;
                }
            }
        }
    
        // check against requirements
        for(int color = 0; color < numColors; color++) {
            for(int i = 0; i < rows; i++) {
                if(rowCount[color][i] != rowReqs[color][i])
                    return false;
            }
            for(int j = 0; j < cols; j++) {
                if(colCount[color][j] != colReqs[color][j])
                    return false;
            }
        }
    
        return true;
    }
};

#endif