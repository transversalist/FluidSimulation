#include <bits/stdc++.h>
#include "raylib.h"

using namespace std;

int pointnum = 150;
float gAngle = 90.0f /180.0f * numbers::pi;
float g = 0.75f;
float dt = 0.0333;
float minDistance = 1.0f;
float maxDistance = 3.0f;
float repulsionAmount = float(0.2);
float attractionAmount = float(0.005);
float velocitywhendistance0 = 0.025;
float wallbounce = 1.0f;
float maxrepulsionvel = 0.07f;
float maxattractionvel = 0.05f;
float zAngle = 90.0f / 180.0f * numbers::pi;
float xAccel = 0.0f;
float yAccel = 0.0f;
float visDistance = 1.0f;
float minvisDistance = 0.1f;
float viscosity = 0.03f;
float maxweight = 1.0f;
bool anglechange = false;
bool zanglechange = false;
float densityradius = 2.0f;


class point { //each point is one of these
    public:
    vector<float> position;
    vector<float> velocity;
    float density;
};


void gravity(vector<point>& points) { //applies gravity
    float xVector = (g*cos(gAngle)-xAccel);
    float yVector = (g*sin(gAngle)-yAccel);
    float newAngle = atan2(yVector, xVector);
    float newForce = sqrt(xVector*xVector+yVector*yVector);
    for (point& p : points) {
        p.velocity = {p.velocity[0] + newForce * sin(zAngle) * dt * cos(newAngle),p.velocity[1] + newForce * sin(zAngle) * dt * sin(newAngle)};
    }
}


void updatepos(vector<point>& points) {
    for (point& p : points) { //updates position and clamps
        if (p.position == vector<float> {p.position[0] + p.velocity[0], (p.position[1] + p.velocity[1])}) {
            p.velocity = {0,0};
            continue;
        }
        p.position = {p.position[0] + p.velocity[0], p.position[1] + p.velocity[1]};
        if (p.position[0] > 16) {
            p.position[0] = 32 - p.position[0];
            p.velocity[0] *= -1*wallbounce;
        }
        else if (p.position[0] < 0) {
            p.position[0] = abs(p.position[0]);
            p.velocity[0] *= -1*wallbounce;
        }
        if (p.position[1] > 16) {
            p.position[1] = 32 - p.position[1];
            p.velocity[1] *= -1*wallbounce;
        }
        else if (p.position[1] < 0) {
            p.position[1] = abs(p.position[1]);
            p.velocity[1] *= -1*wallbounce;
        }
    }
}



float distance(vector<float> pos1, vector<float> pos2) {
    return static_cast<float>(sqrt((pos1[0] - pos2[0]) * (pos1[0]-pos2[0]) + (pos1[1] - pos2[1])*(pos1[1] - pos2[1])));
}

void densityapply(vector<point>& points) {
    for (int i = 0; i < points.size(); i++) {
        points[i].density = 0;
    }
    for (int i = 0; i < points.size()-1; i++) {
        for (int j = i + 1; j < points.size(); j++) {
            float dis = distance(points[i].position, points[j].position);
            if (dis < minvisDistance) {
                points[i].density+=(1-dis/minvisDistance)*(1-dis/minvisDistance);
                points[j].density+=(1-dis/minvisDistance)*(1-dis/minvisDistance);
            }
        }
    }
}

void interaction(vector<point>& points) {
    for (int i = 0; i < points.size() - 1; i++) {
        for (int j = i + 1; j < points.size(); j++) {
            float dis = distance(points[i].position, points[j].position);
            if (dis < minDistance && dis != 0) { //repulsion
                float forcechange = min(float(repulsionAmount * (1 - (dis/minDistance)*(dis/minDistance))),maxrepulsionvel);
                float xpos = points[i].position[0] - points[j].position[0];
                float ypos = points[i].position[1] - points[j].position[1];
                points[i].velocity[0]+= xpos/dis * forcechange;
                points[i].velocity[1]+= ypos/dis * forcechange;
                points[j].velocity[0]-= xpos/dis * forcechange;
                points[j].velocity[1]-= ypos/dis * forcechange;
            }
            else if (dis > minDistance && dis < maxDistance) { //attraction
                float forcechange = -min(float(attractionAmount * (1 - (dis/maxDistance) * (dis/maxDistance))),maxattractionvel);
                float xpos = points[i].position[0] - points[j].position[0];
                float ypos = points[i].position[1] - points[j].position[1];
                points[i].velocity[0]+= xpos/dis * forcechange;
                points[i].velocity[1]+= ypos/dis * forcechange;
                points[j].velocity[0]-= xpos/dis * forcechange;
                points[j].velocity[1]-= ypos/dis * forcechange;
            }
            else if (dis == 0) {
                points[i].velocity[0] += cos(gAngle) * velocitywhendistance0;
                points[i].velocity[1] += sin(gAngle) * velocitywhendistance0;
                points[j].velocity[0] += -cos(gAngle) * velocitywhendistance0;
                points[j].velocity[1] += -sin(gAngle) * velocitywhendistance0;
            }
            if (dis < visDistance && dis > minvisDistance) {
                float weight = max(maxweight - (dis/visDistance),0.0f);
                float velDiffx = points[j].velocity[0] - points[i].velocity[0];
                float velDiffy = points[j].velocity[1] - points[i].velocity[1];
                points[i].velocity[0] += velDiffx*viscosity*weight;
                points[i].velocity[1] += velDiffy*viscosity*weight;
                points[j].velocity[0] -= velDiffx*viscosity*weight;
                points[j].velocity[1] -= velDiffy*viscosity*weight;
            }
        }
    }
}


int main() {

    vector<point> points;
    for (int i = 0; i < pointnum; i++) {
        point temppoint= {{float((0+i)%17),float(16-int(i/16))},{0,0}};
        points.push_back(temppoint);
    }


    InitWindow(256,256,"fluid");
    SetTargetFPS(1/dt);

    while (!WindowShouldClose()) {

        gravity(points);
        densityapply(points);
        interaction(points);
        updatepos(points);
        if (anglechange) {
            gAngle += 2.5f / 180 * numbers::pi; //change
        }
        if (zanglechange) {
            zAngle += 1.0f/180 * numbers::pi;
        }


        BeginDrawing();
            vector<vector<int>> xy = {
                {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
                {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
            };
            ClearBackground(RAYWHITE);


            for (int y = 0; y < 16; y++) {
                for (int x = 0; x < 16; x++) {
                    for (point& p: points) {
                        if (int(p.position[0]) == x && int(p.position[1]) == y) {
                            DrawRectangle((x)*16,(y)*16,16,16,BLACK);
                            xy[x+1][y+1]=1;
                            break;
                        }
                    }
                }
            }

            for (int y = 1; y < 17; y++) {
                for (int x = 1; x < 17; x++) {
                    if (xy[x+1][y] == 1 && xy[x-1][y] == 1 && xy[x][y+1] == 1 && xy[x][y-1] == 1) {
                        DrawRectangle((x-1)*16,(y-1)*16,16,16,BLACK);
                    }
                }
            }


            /*for (point p : points) {
                DrawCircleV(Vector2 {p.position[0]*16,p.position[1]*16}, 4.0f,BLACK);
            }*/

        EndDrawing();
    }

    return 0;
}