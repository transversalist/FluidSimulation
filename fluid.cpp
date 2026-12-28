#include <bits/stdc++.h>
#include "ncurses.h"

using namespace std;
const float pi=4;
const int pointnum = 150;
 float gAngle = 90.0f /180.0f * pi;
const float g = 0.75f;
const float dt = 0.0333;
const float minDistance = 1.0f;
const float maxDistance = 3.0f;
const float repulsionAmount = float(0.2);
const float attractionAmount = float(0.005);
const float velocitywhendistance0 = 0.025;
const float wallbounce = 1.0f;
const float maxrepulsionvel = 0.05f;
const float maxattractionvel = 0.05f;
 float zAngle = 90.0f / 180.0f * pi;
const float xAccel = 0.0f;
const float yAccel = 0.0f;
const float visDistance = 1.0f;
const float minvisDistance = 0.1f;
const float viscosity = 0.03f;
const float maxweight = 1.0f;
const bool anglechange = false;
 bool zanglechange = true;

class point { //each point is one of these
    public:
    float position[2]={};
    float velocity[2]={};
};


void gravity(vector<point>& points) { //applies gravity
    float xVector = (g*cos(gAngle)-xAccel);
    float yVector = (g*sin(gAngle)-yAccel);
    float newAngle = atan2(yVector, xVector);
    float newForce = sqrt(xVector*xVector+yVector*yVector);
    for (point& p : points) {
        p.velocity[0] += newForce * sin(zAngle) * dt * cos(newAngle);
        p.velocity[1] += newForce * sin(zAngle) * dt * sin(newAngle);
    }
}


void updatepos(vector<point>& points) {
    for (point& p : points) { //updates position and clamps
        if (p.position[0]==p.position[0] + p.velocity[0]&&p.position[1]==p.position[1] + p.velocity[1]){
            p.velocity[0]=0;
            p.velocity[1]=0;
            continue;
        }
        p.position[0]+=p.velocity[0];
        p.position[1]+=p.velocity[1];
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
            else if (dis == 0) { //when points are at the same position
                points[i].velocity[0] += cos(gAngle) * velocitywhendistance0;
                points[i].velocity[1] += sin(gAngle) * velocitywhendistance0;
                points[j].velocity[0] += -cos(gAngle) * velocitywhendistance0;
                points[j].velocity[1] += -sin(gAngle) * velocitywhendistance0;
            }
            if (dis < visDistance && dis > minvisDistance) { //viscosity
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
    initscr();
    cbreak();
    noecho();
    vector<point> points;
    for (int i = 0; i < pointnum; i++) {
        point temppoint= {{float((0+i)%17),float(16-int(i/16))},{0,0}};
        points.push_back(temppoint);
    }

    while (true) {
        clear();
        if (anglechange) {
            gAngle += 2.5f / 180 * pi; //change
        }
        if (zanglechange) {
            zAngle += 1.0f/180 * pi;
        }
        bool xy[18][18] = {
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

            for (point p : points) {
                move(p.position[1],p.position[0]);
                printw("█");
            }
        refresh();
    }
    endwin();
    return 0;
}