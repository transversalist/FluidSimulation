#include <iostream>
#include <bits/stdc++.h>
#include "raylib.h"

using namespace std;

static float dt = 0.033;
static float g = -10;
static float thres = 1.0;
static int diviterations = 10;
float gangle = 90 * numbers::pi/180;

struct velocities {
    vector<vector<float>> vert;
    vector<vector<float>> horz;
    vector<vector<int>> cells;
};

bool touchside(vector<vector<int>> cells, vector<int> i) {
    int counter=0;
    for (int k = 1; k <= i[0]; k++) {
        if (cells[i[0]-k][i[1]] == 1) {
            counter+=1;
        }
    }
    if (counter == i[0]) {
        return true;
    }

    counter=0;
    for (int k = 1; k <= 15-i[0]; k++) {
        if (cells[i[0]+k][i[1]] == 1) {
            counter+=1;
        }
    }
    if (counter == 15-i[0]) {
        return true;
    }

    counter=0;
    for (int k = 1; k <= i[1]; k++) {
        if (cells[i[0]][i[1]-k] == 1) {
            counter+=1;
        }
    }
    if (counter == i[1]) {
        return true;
    }

    counter=0;
    for (int k = 1; k <= 15-i[1]; k++) {
        if (cells[i[0]][i[1]+k] == 1) {
            counter+=1;
        }
    }
    if (counter == 15-i[1]) {
        return true;
    }
    return false;
}



velocities gravity(vector<vector<int>> cells, vector<vector<float>> vert, vector<vector<float>> horz) {
    vector<vector<int>> filled = {};
    int vi = 0;
    for (vector<int> v : cells) {
        for (int i = 0; i < v.size(); i++) {
            if (v[i] == 1) {
                filled.push_back({vi,i});
            }
        }
        vi += 1;
    }

    for (vector<int> i : filled) {
        if (!touchside(cells,i)) {
            vert[i[0]][i[1]] += sin(gangle) * dt * g;
            horz[i[0]][i[1]] += cos(gangle) * dt * g;
        }
    }
    int n = 0;

    while (n < diviterations) {
        for (vector<int> i:filled) {
            if (touchside(cells, i)) {
                if (i[0] != 15 && i[0] != 0 && i[1] != 15 && i[1] != 0) {
                    float divergence = vert[i[0]+1][i[1]]+horz[i[0]][i[1]+1]-vert[i[0]][i[1]]-horz[i[0]][i[1]];
                    vert[i[0]][i[1]]+=divergence/4;
                    horz[i[0]][i[1]]+=divergence/4;
                    vert[i[0]+1][i[1]]-=divergence/4;
                    horz[i[0]][i[1]+1]-=divergence/4;
                }
                else if (i[0] == 0 && i[1] != 15 && i[1] != 0) {
                    float divergence = vert[i[0]+1][i[1]]+horz[i[0]][i[1]+1]-horz[i[0]][i[1]];
                    horz[i[0]][i[1]]+=divergence/3;
                    vert[i[0]+1][i[1]]-=divergence/3;
                    horz[i[0]][i[1]+1]-=divergence/3;
                }
                else if (i[0] == 0 && i[1] == 0) {
                    float divergence = vert[i[0]+1][i[1]]+horz[i[0]][i[1]+1];
                    vert[i[0]+1][i[1]]-=divergence/2;
                    horz[i[0]][i[1]+1]-=divergence/2;
                }
                else if (i[0] == 0 && i[1] == 15) {
                    float divergence = vert[i[0]+1][i[1]]-horz[i[0]][i[1]];
                    horz[i[0]][i[1]]+=divergence/2;
                    vert[i[0]+1][i[1]]-=divergence/2;
                }
                else if (i[0] == 15 && i[1] != 15 && i[1] != 0) {
                    float divergence =horz[i[0]][i[1]+1]-vert[i[0]][i[1]]-horz[i[0]][i[1]];
                    vert[i[0]][i[1]]+=divergence/3;
                    horz[i[0]][i[1]]+=divergence/3;
                    horz[i[0]][i[1]+1]-=divergence/3;
                }
                else if (i[0] == 15 && i[1] == 15) {
                    float divergence = -1 * (vert[i[0]][i[1]]+horz[i[0]][i[1]]);
                    vert[i[0]][i[1]]+=divergence/2;
                    horz[i[0]][i[1]]+=divergence/2;
                }
                else if (i[0] == 15 && i[1] == 0) {
                    float divergence = horz[i[0]][i[1]+1]-vert[i[0]][i[1]];
                    vert[i[0]][i[1]]+=divergence/2;
                    horz[i[0]][i[1]+1]-=divergence/2;
                }
                else if (i[1] == 0 && i[0] != 15 && i[0] != 0) {
                    float divergence = vert[i[0]+1][i[1]]+horz[i[0]][i[1]+1]-vert[i[0]][i[1]];
                    vert[i[0]][i[1]]+=divergence/3;
                    vert[i[0]+1][i[1]]-=divergence/3;
                    horz[i[0]][i[1]+1]-=divergence/3;
                }
                else if (i[1] == 15 && i[0] != 15 && i[0] != 0) {
                    float divergence = vert[i[0]+1][i[1]]-vert[i[0]][i[1]]-horz[i[0]][i[1]];
                    vert[i[0]][i[1]]+=divergence/3;
                    horz[i[0]][i[1]]+=divergence/3;
                    vert[i[0]+1][i[1]]-=divergence/3;
                }
            }
        }
        n+=1;
    }

    /*for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 16; j++) {
            if (vert[i][j] > 1) {
                vert[i][j] = 1;
            }
            if (vert[i][j] < -1) {
                vert[i][j] = -1;
            }
            if (horz[i][j] > 1) {
                horz[i][j] = 1;
            }
            if (horz[i][j] < -1) {
                horz[i][j] = -1;
            }
        }
    }*/

    /*for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 16; j++) {
            if (vert[i][j] != 0) {
                cells[i][j] = 1;
                continue;
            }
            if (horz[i][j] != 0) {
                cells[i][j] = 1;
            }
        }
    }*/

    return {vert,horz,cells};
}


velocities updatee(vector<vector<int>> cells, vector<vector<float>> vert, vector<vector<float>> horz) {

        vector<vector<int>> newcells={
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    };

    vector<vector<float>> newvert = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    };

    vector<vector<float>> newhorz = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    };

    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 16; j++) {
            if (cells[i][j] == 1) {
                //float movev = max(min(double(vert[i][j]/thres),1.0),-1.0);
                //float moveh = max(min(double(horz[i][j]/thres),1.0),-1.0);
                float movev = vert[i][j]/thres;
                float moveh = horz[i][j]/thres;
                newcells[min(max(i+int(movev),0),15)][min(max(j+int(moveh),0),15)]=1;
                newvert[min(max(i+int(movev),0),15)][min(max(j+int(moveh),0),15)]=vert[i][j];
                newhorz[min(max(i+int(movev),0),15)][min(max(j+int(moveh),0),15)]=horz[i][j];
            }
        }
    }
    return {newvert,newhorz, newcells};
}





int main() {
    vector<vector<int>> cells={
        {0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0},
        {0,0,0,0,0,0,1,0,1,1,0,0,0,0,0,0},
        {0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0},
        {0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0},
        {0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
        {0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
        {0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
        {0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
        {0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
        {0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
        {0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
        {0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0},
        {0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    };

    int particles = 0;
    for (vector<int> v : cells) {
        for (int i : v) {
            if (i == 0) {
                particles++;
            }
        }
    }

    vector<vector<float>> vert = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    };

    vector<vector<float>> horz = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    };

    InitWindow(512,512,"fluid");
    SetTargetFPS(30);


    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        vector<vector<int>> printcells = cells;
        reverse(printcells.begin(),printcells.end());

        for (int y = 0; y < 16; y++) {
            for (int x = 0; x < 16; x++) {
                if (printcells[y][x] == 1) {
                    DrawRectangle(x * 32, y * 32,32,32,BLACK);
                }
            }
        }

        EndDrawing();


        auto [tmpvert,tmphorz,tmpcells] = gravity(cells,vert,horz);

        auto [vertt,horzz,cellss] = updatee(tmpcells,tmpvert,tmphorz);
        cells = cellss;
        vert = vertt;
        horz = horzz;
        gangle += numbers::pi/18;
        this_thread::sleep_for(chrono::milliseconds(int(dt*1000)));
    }


    return 0;
}
