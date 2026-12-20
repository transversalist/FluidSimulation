#include <bits/stdc++.h>
#include "raylib.h"

using namespace std;

int pointnum = 200;
float gAngle = 90.0f /180.0f * numbers::pi;
float g = 1.0f;
float dt = 0.0333;
float minDistance = 1.0f;
float maxDistance = 3.0f;
float repulsionAmount = float(0.1);
float attractionAmount = float(0.005);
float velocitywhendistance0 = 0.025;
float wallbounce = 0.6f;
float maxrepulsionvel = 0.05f;
float maxattractionvel = 0.05f;
float zAngle = 90.0f / 180.0f * numbers::pi;
float xAccel = 0.0f;
float yAccel = 0.0f;



class point { //each point is one of these
    public:
    vector<float> position;
    vector<float> velocity;

};


vector<point> gravity(vector<point> points) { //applies gravity
    float xVector = (g*cos(gAngle)-xAccel);
    float yVector = (g*sin(gAngle)-yAccel);
    float newAngle = atan2(yVector, xVector);
    float newForce = sqrt(pow(xVector,2)+pow(yVector,2));
    for (point& p : points) {
        p.velocity = {p.velocity[0] + newForce * sin(zAngle) * dt * cos(newAngle),p.velocity[1] + newForce * sin(zAngle) * dt * sin(newAngle)};
    }
    return points;
}


vector<point> updatepos(vector<point> points) {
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
    return points;
}


float distance(vector<float> pos1, vector<float> pos2) {
    return static_cast<float>(sqrt(pow(pos1[0] - pos2[0],2) + pow(pos1[1] - pos2[1],2)));
}


vector<point> repulsion(vector<point> points) {
    for (int i = 0; i < points.size() - 1; i++) {
        for (int j = i + 1; j < points.size(); j++) {
            if (distance(points[i].position, points[j].position) < minDistance && distance(points[i].position, points[j].position) != 0) {
                float angle;
                float forcechange = min(float(repulsionAmount * (1 - pow(distance(points[i].position, points[j].position)/minDistance,2))),maxrepulsionvel);
                float xpos = points[i].position[0] - points[j].position[0];
                float ypos = points[i].position[1] - points[j].position[1];
                if (xpos != 0) {
                    angle = atan(ypos / xpos);
                } else {
                    angle = ypos / abs(ypos) * numbers::pi / 2;
                }
                if (xpos > 0 && ypos > 0) {
                    points[i].velocity[0] += forcechange * cos(angle);
                    points[i].velocity[1] += forcechange * sin(angle);
                    points[j].velocity[0] += forcechange * cos(angle - numbers::pi);
                    points[j].velocity[1] += forcechange * sin(angle - numbers::pi);
                } else if (xpos < 0 && ypos < 0) {
                    points[j].velocity[0] += forcechange * cos(angle);
                    points[j].velocity[1] += forcechange * sin(angle);
                    points[i].velocity[0] += forcechange * cos(angle - numbers::pi);
                    points[i].velocity[1] += forcechange * sin(angle - numbers::pi);
                } else if (xpos < 0 && ypos > 0) {
                    points[i].velocity[0] += forcechange * cos(numbers::pi + angle);
                    points[i].velocity[1] += forcechange * sin(numbers::pi + angle);
                    points[j].velocity[0] += forcechange * cos(angle);
                    points[j].velocity[1] += forcechange * sin(angle);
                } else if (xpos > 0 && ypos < 0) {
                    points[j].velocity[0] += forcechange * cos(numbers::pi + angle);
                    points[j].velocity[1] += forcechange * sin(numbers::pi + angle);
                    points[i].velocity[0] += forcechange * cos(angle);
                    points[i].velocity[1] += forcechange * sin(angle);
                } else if (xpos == 0) {
                    if (angle == numbers::pi / 2) {
                        points[i].velocity[1] += forcechange;
                        points[j].velocity[1] -= forcechange;
                    } else {
                        points[i].velocity[1] -= forcechange;
                        points[j].velocity[1] += forcechange;
                    }
                } else if (ypos == 0) {
                    if (xpos > 0) {
                        points[i].velocity[0] += forcechange;
                        points[j].velocity[0] -= forcechange;
                    } else {
                        points[i].velocity[0] -= forcechange;
                        points[j].velocity[0] += forcechange;
                    }
                }
            } else if (distance(points[i].position, points[j].position) == 0) {
                points[i].velocity[0] += cos(gAngle) * velocitywhendistance0;
                points[i].velocity[1] += sin(gAngle) * velocitywhendistance0;
                points[j].velocity[0] += -cos(gAngle) * velocitywhendistance0;
                points[j].velocity[1] += -sin(gAngle) * velocitywhendistance0;
            }
        }
    }
    return points;
}


vector<point> attraction(vector<point> points) {
    for (int i = 0; i < points.size() - 1; i++) {
        for (int j = i + 1; j < points.size(); j++) {
            if (distance(points[i].position, points[j].position) > minDistance && distance(points[i].position, points[j].position) < maxDistance) {
                float angle;
                float forcechange = -min(float(attractionAmount * (1 - pow(distance(points[i].position, points[j].position)/maxDistance,2))),maxattractionvel);
                float xpos = points[i].position[0] - points[j].position[0];
                float ypos = points[i].position[1] - points[j].position[1];
                if (xpos != 0) {
                    angle = atan(ypos / xpos);
                } else {
                    angle = ypos / abs(ypos) * numbers::pi / 2;
                }
                if (xpos > 0 && ypos > 0) {
                    points[i].velocity[0] += forcechange * cos(angle);
                    points[i].velocity[1] += forcechange * sin(angle);
                    points[j].velocity[0] += forcechange * cos(angle - numbers::pi);
                    points[j].velocity[1] += forcechange * sin(angle - numbers::pi);
                } else if (xpos < 0 && ypos < 0) {
                    points[j].velocity[0] += forcechange * cos(angle);
                    points[j].velocity[1] += forcechange * sin(angle);
                    points[i].velocity[0] += forcechange * cos(angle - numbers::pi);
                    points[i].velocity[1] += forcechange * sin(angle - numbers::pi);
                } else if (xpos < 0 && ypos > 0) {
                    points[i].velocity[0] += forcechange * cos(numbers::pi + angle);
                    points[i].velocity[1] += forcechange * sin(numbers::pi + angle);
                    points[j].velocity[0] += forcechange * cos(angle);
                    points[j].velocity[1] += forcechange * sin(angle);
                } else if (xpos > 0 && ypos < 0) {
                    points[j].velocity[0] += forcechange * cos(numbers::pi + angle);
                    points[j].velocity[1] += forcechange * sin(numbers::pi + angle);
                    points[i].velocity[0] += forcechange * cos(angle);
                    points[i].velocity[1] += forcechange * sin(angle);
                } else if (xpos == 0) {
                    if (angle == numbers::pi / 2) {
                        points[i].velocity[1] += forcechange;
                        points[j].velocity[1] -= forcechange;
                    } else {
                        points[i].velocity[1] -= forcechange;
                        points[j].velocity[1] += forcechange;
                    }
                } else if (ypos == 0) {
                    if (xpos > 0) {
                        points[i].velocity[0] += forcechange;
                        points[j].velocity[0] -= forcechange;
                    } else {
                        points[i].velocity[0] -= forcechange;
                        points[j].velocity[0] += forcechange;
                    }
                }
            } else if (distance(points[i].position, points[j].position) == 0) {
                points[i].velocity[0] += cos(gAngle) * velocitywhendistance0;
                points[i].velocity[1] += sin(gAngle) * velocitywhendistance0;
                points[j].velocity[0] += -cos(gAngle) * velocitywhendistance0;
                points[j].velocity[1] += -sin(gAngle) * velocitywhendistance0;
            }
        }
    }
    return points;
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

        points = gravity(points);
        points = repulsion(points);
        points = attraction(points);
        points = updatepos(points);
        //gAngle += 1.0f / 180 * numbers::pi; //change
        //zAngle += 1.0f/180 * numbers::pi;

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
                    for (point p: points) {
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
