#pragma once
#include "world.h"

float seatRadiusOf(const Ride& ride);

const Ride* findRide(const World& world, Vector2 pos);

void updateRides(World& world, float simDt, bool canRepair);

float swingAngle(const Ride& r, int seat);

Vector2 swingSeatPos(const Ride& r, int seat);