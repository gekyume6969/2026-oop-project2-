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
            cout << "Cannot open file: " << filename << endl;
            return;
        }

        int C, M, N;
        fin >> C >> M >> N;

        board = Board(M, N);

        // read requirements and store them
        vector<vector<int>> rowReqs(C, vector<int>(M));
        vector<vector<int>> colReqs(C, vector<int>(N));

        for(int color = 0; color < C; color++) {

            for(int i = 0; i < M; i++)
                fin >> rowReqs[color][i];

            for(int i = 0; i < N; i++)
                fin >> colReqs[color][i];

            int X1;
            fin >> X1;

            for(int i = 0; i < X1; i++) {
                int r, c;
                fin >> r >> c;
                board.setLocked(r, c, color);
            }
        }

        // pass requirements to board
        board.setRequirements(rowReqs, colReqs, C);

        // blocked cells
        int X2;
        fin >> X2;

        for(int i = 0; i < X2; i++) {
            int r, c;
            fin >> r >> c;
            board.setBlocked(r, c);
        }

        // parts
        int id = 0;

        while(true) {

            int color, rows, cols;
            fin >> color >> rows >> cols;

            if(fin.fail()) break;

            vector<vector<int>> shape(rows, vector<int>(cols));

            for(int i = 0; i < rows; i++)
                for(int j = 0; j < cols; j++)
                    fin >> shape[i][j];

            parts.push_back(Part(id, color, rows, cols, shape));
            id++;
        }

        fin.close();

        cout << "Level loaded successfully." << endl;
    }
};

#endif