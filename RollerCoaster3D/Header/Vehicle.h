#pragma once

void initVehicle(unsigned int wagonTexture);
void drawVehicle();
void addPassenger();            // Space
bool startRide();               // Enter
void pressSeatKey(int seat);    // tasteri 1-8, seat ide od 0 do 7
void updateVehicle(float dt);