#pragma once
#include <glm/glm.hpp>

void initVehicle(unsigned int wagonTexture);
void drawVehicle();
void addPassenger();            // Space
bool startRide();               // Enter
void pressSeatKey(int seat);    // tasteri 1-8, seat ide od 0 do 7
void updateVehicle(float dt);
bool isRiderViewActive();     // ima li putnika, tj. da li gledamo iz vagona
glm::mat4 getRiderFrame();    // polozaj i orijentacija ociju na prednjem sjedistu
bool isRiderSick();    // da li je pozlilo putniku kroz kojeg gledamo