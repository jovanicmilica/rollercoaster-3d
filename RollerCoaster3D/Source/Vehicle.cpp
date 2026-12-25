#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "../Header/Vehicle.h"
#include "../Header/Renderer.h"
#include "../Header/Track.h"

static const int SEAT_COUNT = 8;
static const float TRAIN_LENGTH = 4.6f;                    // metri
static const float TRAIN_WIDTH = 1.8f;
static const float WHEEL_BASE = 3.0f;                      // razmak prednjih i zadnjih tockova
static const float START_FRONT_S = TRAIN_LENGTH + 1.0f;    // polozaj prednjeg kraja na startu

static float frontS = 0.0f;       // put od pocetka pruge do prednjeg kraja vozila
static unsigned int wagonTex;
static int humanModel, bodyModel;
static int shoulderBelt, lapBelt;

static const float CRUISE_SPEED = 12.0f;         // m/s
static const float ACCELERATION = 6.0f;          // m/s^2
static const float BRAKE_DECELERATION = 8.0f;    // m/s^2
static const float STOP_DURATION = 10.0f;        // sekunde
static const float RETURN_SPEED = 3.0f;          // m/s

enum class RideState { LOADING, ACCELERATING, RIDING, BRAKING, STOPPED, RETURNING, UNLOADING };

struct Seat
{
    bool occupied = false;
    bool buckled = false;
    bool sick = false;
};

static Seat seats[SEAT_COUNT];
static RideState state = RideState::LOADING;
static float speed = 0.0f;
static float stopTimer = 0.0f;

// Polozaj i orijentacija vagona na pruzi
static glm::mat4 vehicleFrame()
{
    float center = frontS - TRAIN_LENGTH * 0.5f;
    glm::vec3 rear = getTrackPointAt(center - WHEEL_BASE * 0.5f);
    glm::vec3 front = getTrackPointAt(center + WHEEL_BASE * 0.5f);
    return makeFrame((rear + front) * 0.5f, front - rear);
}

// Dio vagona: pos i size su u lokalnim koordinatama roditelja
static glm::mat4 part(const glm::mat4& parent, glm::vec3 pos, glm::vec3 size)
{
    return glm::scale(glm::translate(parent, pos), size);
}

// Mjesta 1 i 2 su u prvom redu, 3 i 4 u drugom...
static glm::vec3 seatPosition(int i)
{
    int row = i / 2;
    float x = (i % 2 == 0) ? -0.42f : 0.42f;
    return glm::vec3(x, 0.5f, -1.5f + row * 1.0f);    // naprijed je -Z
}

static void drawBox(const glm::mat4& frame)
{
    const float T = 0.1f;     // debljina zida
    const float H = 0.6f;     // visina zida
    const float Y = 0.5f + H * 0.5f;

    drawTexturedCube(part(frame, { 0, 0.45f, 0 }, { TRAIN_WIDTH, T, TRAIN_LENGTH }), wagonTex);   // pod

    float x = (TRAIN_WIDTH - T) * 0.5f;
    drawTexturedCube(part(frame, { -x, Y, 0 }, { T, H, TRAIN_LENGTH }), wagonTex);    // lijevo
    drawTexturedCube(part(frame, { x, Y, 0 }, { T, H, TRAIN_LENGTH }), wagonTex);    // desno

    float z = (TRAIN_LENGTH - T) * 0.5f;
    drawTexturedCube(part(frame, { 0, Y, -z }, { TRAIN_WIDTH - 2 * T, H, T }), wagonTex);   // naprijed
    drawTexturedCube(part(frame, { 0, Y,  z }, { TRAIN_WIDTH - 2 * T, H, T }), wagonTex);   // nazad
}

static void drawWheels(const glm::mat4& frame)
{
    for (float x : { -0.6f, 0.6f })
        for (float z : { -WHEEL_BASE * 0.5f, WHEEL_BASE * 0.5f })
            drawCube(part(frame, { x, 0.23f, z }, { 0.15f, 0.34f, 0.4f }), { 0.1f, 0.1f, 0.1f });
}

static void drawSeat(const glm::mat4& frame, int i)
{
    glm::mat4 seat = glm::translate(frame, seatPosition(i));
    glm::vec3 dark(0.15f, 0.15f, 0.18f);
    glm::vec3 leather(0.55f, 0.12f, 0.12f);

    drawCube(part(seat, { 0, 0.05f, 0 }, { 0.4f, 0.1f, 0.4f }), dark);          // postolje
    drawCube(part(seat, { 0, 0.18f, 0 }, { 0.6f, 0.16f, 0.55f }), leather);     // jastuk
    drawCube(part(seat, { 0, 0.60f, 0.30f }, { 0.6f, 0.7f, 0.1f }), leather);       // naslon
    drawCube(part(seat, { 0, 1.04f, 0.30f }, { 0.35f, 0.18f, 0.12f }), dark);       // naslon za glavu
}

void initVehicle(unsigned int wagonTexture)
{
    wagonTex = wagonTexture;
    frontS = START_FRONT_S;
    humanModel = loadModel("Models/human.obj");
    bodyModel = loadModel("Models/human_body.obj");
    shoulderBelt = createStrip({ 0.01f, 0.62f, 0.10f }, { -0.11f, 0.225f, 0 }, { 0, 0, -0.14f }, 0.05f);
    lapBelt = createStrip({ 0, 0.455f, 0.09f }, { 0.19f, 0, 0 }, { 0, 0, -0.135f }, 0.05f);
}

static void drawPassenger(const glm::mat4& frame, int i)
{
    glm::mat4 m = glm::translate(frame, seatPosition(i));
    glm::vec3 tint = seats[i].sick ? glm::vec3(0.35f, 1.0f, 0.35f) : glm::vec3(1.0f);

    // Na mjestu 1 je kamera, pa tog putnika crtamo bez glave
    drawModel(i == 0 ? bodyModel : humanModel, m, tint);

    if (seats[i].buckled)
    {
        glm::vec3 yellow(0.95f, 0.8f, 0.1f);
        drawStrip(shoulderBelt, m, yellow);
        drawStrip(lapBelt, m, yellow);
    }
}

void drawVehicle()
{
    glm::mat4 frame = vehicleFrame();

    drawBox(frame);
    drawWheels(frame);
    for (int i = 0; i < SEAT_COUNT; i++)
    {
        drawSeat(frame, i);
        if (seats[i].occupied) drawPassenger(frame, i);
    }
}

static bool anyPassengers()
{
    for (const Seat& s : seats)
        if (s.occupied) return true;
    return false;
}

void addPassenger()
{
    if (state != RideState::LOADING) return;

    for (Seat& s : seats)
    {
        if (!s.occupied)
        {
            s.occupied = true;
            return;
        }
    }
}

bool startRide()
{
    if (state != RideState::LOADING || !anyPassengers()) return false;

    for (const Seat& s : seats)
        if (s.occupied && !s.buckled) return false;    // neko nije vezan

    speed = 0.0f;
    state = RideState::ACCELERATING;
    return true;
}

void pressSeatKey(int seat)
{
    if (seat < 0 || seat >= SEAT_COUNT || !seats[seat].occupied) return;

    switch (state)
    {
    case RideState::LOADING:
        seats[seat].buckled = true;
        break;

    case RideState::ACCELERATING:
    case RideState::RIDING:
        seats[seat].sick = true;
        state = RideState::BRAKING;
        break;

    case RideState::BRAKING:
    case RideState::STOPPED:
        seats[seat].sick = true;    // vozilo vec staje, samo pozli jos jednom
        break;

    case RideState::UNLOADING:
        seats[seat] = Seat();
        if (!anyPassengers()) state = RideState::LOADING;
        break;

    default:
        break;
    }
}

// ravno = 1, uzbrdica < 1, nizbrdica > 1
static float speedFactor()
{
    float center = frontS - TRAIN_LENGTH * 0.5f;
    glm::vec3 a = getTrackPointAt(center - 0.5f);
    glm::vec3 b = getTrackPointAt(center + 0.5f);

    float length = glm::distance(a, b);
    if (length < 0.001f) return 1.0f;

    float sinAngle = (b.y - a.y) / length;    // +1 uzbrdo, -1 nizbrdo
    return glm::clamp(1.0f - 0.9f * sinAngle, 0.3f, 2.0f);
}

static void stopVehicle()
{
    speed = 0.0f;
    stopTimer = STOP_DURATION;
    state = RideState::STOPPED;
}

static void advance(float dt)
{
    frontS += speed * dt;

    if (frontS >= getTrackLength())
    {
        frontS = getTrackLength();
        speed = 0.0f;
        if (state == RideState::BRAKING) stopVehicle();
        else state = RideState::RETURNING;
    }
}

void updateVehicle(float dt)
{
    switch (state)
    {
    case RideState::ACCELERATING:
        speed += ACCELERATION * dt;
        if (speed >= CRUISE_SPEED)
        {
            speed = CRUISE_SPEED;
            state = RideState::RIDING;
        }
        advance(dt);
        break;

    case RideState::RIDING:
        speed = CRUISE_SPEED * speedFactor();
        advance(dt);
        break;

    case RideState::BRAKING:
        speed -= BRAKE_DECELERATION * dt;
        if (speed <= 0.0f) stopVehicle();
        else advance(dt);
        break;

    case RideState::STOPPED:
        stopTimer -= dt;
        if (stopTimer <= 0.0f) state = RideState::RETURNING;
        break;

    case RideState::RETURNING:
        frontS -= RETURN_SPEED * dt;
        if (frontS <= START_FRONT_S)
        {
            frontS = START_FRONT_S;
            for (Seat& s : seats) s.buckled = false;
            state = RideState::UNLOADING;
        }
        break;

    default:    // LOADING i UNLOADING: vozilo miruje
        break;
    }
}

bool isRiderViewActive()
{
    return anyPassengers();
}

glm::mat4 getRiderFrame()
{
    glm::vec3 eyes = seatPosition(0) + glm::vec3(0, 1.0f, -0.05f);    // visina ociju iznad sjedista 1
    return glm::translate(vehicleFrame(), eyes);
}

bool isRiderSick()
{
    return seats[0].sick;
}