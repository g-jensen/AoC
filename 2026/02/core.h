#pragma once

#include <stdio.h>

#define WAYPOINTS_MAX 1024
#define WAYPOINTS_COUNT 6

size_t waypoint_to_index(char waypoint);
size_t read_waypoints(char *waypoints_buf);
int waypoint_distance(size_t next_index, size_t current_index);
