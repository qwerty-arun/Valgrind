#include "physics.h"

Physics::Physics() {
    data = new int[100];
}

Physics::~Physics() {
    // BUG: memory leak (forgot delete[])
}