#ifndef CELL_H
#define CELL_H

struct Cell {
    bool blocked = false;     // X
    bool locked = false;      // =
    int color = -1;

    int partID = -1;

    bool occupied = false;
};

#endif
