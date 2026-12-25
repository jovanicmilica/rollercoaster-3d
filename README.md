# RollerCoaster3D

A 3D roller coaster simulation in C++ and OpenGL 3.3. Board passengers, buckle them up and ride along in first person from the front seat.

## Features
- Curved 3D track with three hills, rails, sleepers and pillars
- Textured wagon with eight seats
- Humanoid passenger models with seat belts built from triangle strips
- Speed that depends on the slope of the track
- Mouse look, both from the ground and from the front seat
- Sickness: the wagon brakes, waits 10 seconds and slowly returns to the start
- Green passenger model when someone gets sick, or a green screen filter when it is the front-seat rider
- Phong lighting with configurable position, color and intensity

## Controls
- Mouse	- Look around
- Space	- Add a passenger
- Enter	- Start the ride (everyone must be buckled up)
- 1-8, before the ride	- Buckle up the passenger in that seat
- 1-8, during the ride - Make that passenger sick
- 1-8, after the return -	Remove that passenger
- Esc	- Exit

## Project structure
- Source, Header - Application code
- Shaders	- GLSL shaders for the scene and the screen overlay
- Models - Passenger models
- Textures - Wagon and name tag textures
