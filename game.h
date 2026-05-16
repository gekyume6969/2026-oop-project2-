// ========================= Game.h =========================

#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <vector>
#include <string>

#include "board.h"
#include "part.h"
#include "file.h"

using namespace std;

class Game {

private:

    Board board;

    vector<Part> parts;

public:

    // start game
    void start() {
        string filename;
        cout << "Enter level file path: ";
        getline(cin, filename);              // reads the whole line, spaces included
    
        FileManager::loadLevel(filename, board, parts);
        cin.clear();
        cin.ignore(10000, '\n');
        gameLoop();
    }

    // main loop
    void gameLoop() {

        while(true) {

            cout << endl;

            board.printBoard();

            cout << endl;

            printParts();

            cout << endl;

            int choice;

            cout
                << "Choose part ID (-1 exit): ";

            cin >> choice;

            if(choice == -1) {

                break;
            }

            if(choice < 0 ||
               choice >= parts.size()) {

                cout
                    << "Invalid ID."
                    << endl;

                continue;
            }

            // after returning from controlPart
            controlPart(parts[choice]);

            if(board.checkWin()) {
                cout << endl;
                board.printBoard();
                cout << "Puzzle solved!" << endl;
                break;
            }
        }
    }

    // print all parts
    void printParts() {

        cout
            << "========== Parts =========="
            << endl;

        for(int i = 0; i < parts.size(); i++) {

            cout
                << "Part "
                << parts[i].getID();

            if(parts[i].isPlaced()) {

                cout << " [Placed]";
            }

            cout << endl;
        }
    }

    // control selected part
    void controlPart(Part& part) {

        while(true) {

            cout << endl;

            part.print();

            cout << endl;

            cout
                << "[1] Rotate\n"
                << "[2] Place\n"
                << "[3] Remove\n"
                << "[0] Back\n";

            int cmd;

            cin >> cmd;

            if(cmd == 0) {

                break;
            }

            // rotate
            if(cmd == 1) {

                part.rotate();

                cout
                    << "Rotated."
                    << endl;
            }

            // place
            else if(cmd == 2) {

                int row;
                int col;

                cout
                    << "Enter row col: ";

                cin >> row >> col;

                board.placePart(
                    part,
                    row,
                    col
                );
            }

            // remove
            else if(cmd == 3) {

                board.removePart(part);

                cout
                    << "Removed."
                    << endl;
            }
        }
    }
};

#endif