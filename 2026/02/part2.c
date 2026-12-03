// Assumes that at least one of each waypoint is present.

#include "core.h"

int main() {
	char waypoints_buf[WAYPOINTS_MAX];
	size_t waypoints_len = read_waypoints(waypoints_buf);
	if (waypoints_len == 0) return 1;

	size_t total_distance = WAYPOINTS_COUNT*waypoints_len - (WAYPOINTS_COUNT-1);
	printf("%ld\n", total_distance);
}
