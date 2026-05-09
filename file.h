// ========================= FileManager.h =========================

#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "board.h"
#include "part.h"

using namespace std;

class FileManager {

public:

    static void loadLevel(
        string filename,
        Board& board,
        vector<Part>& parts
    ) {

        ifstream fin(filename);

        if(!fin) {

            cout
                << "Cannot open file: "
                << filename
                << endl;

            return;
        }

        int C;
        int M;
        int N;

        fin >> C >> M >> N;

        // create board
        board = Board(M, N);

        // requirements
        // currently only skip reading
        // later can save into board

        for(int color = 0; color < C; color++) {

            // row requirements
            for(int i = 0; i < M; i++) {

                int temp;

                fin >> temp;
            }

            // col requirements
            for(int i = 0; i < N; i++) {

                int temp;

                fin >> temp;
            }

            // locked cells
            int X1;

            fin >> X1;

            for(int i = 0; i < X1; i++) {

                int r;
                int c;

                fin >> r >> c;

                board.setLocked(
                    r,
                    c,
                    color
                );
            }
        }

        // blocked cells
        int X2;

        fin >> X2;

        for(int i = 0; i < X2; i++) {

            int r;
            int c;

            fin >> r >> c;

            board.setBlocked(r, c);
        }

        // parts
        int id = 0;

        while(true) {

            int color;
            int rows;
            int cols;

            fin >> color >> rows >> cols;

            if(fin.fail()) {

                break;
            }

            vector<vector<int>> shape(
                rows,
                vector<int>(cols)
            );

            for(int i = 0; i < rows; i++) {

                for(int j = 0; j < cols; j++) {

                    fin >> shape[i][j];
                }
            }

            Part newPart(
                id,
                color,
                rows,
                cols,
                shape
            );

            parts.push_back(newPart);

            id++;
        }

        fin.close();

        cout
            << "Level loaded successfully."
            << endl;
    }
};

#endif