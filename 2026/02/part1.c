#include "core.h"

int main() {
	char waypoints_buf[WAYPOINTS_MAX];
	size_t waypoints_len = read_waypoints(waypoints_buf);
	if (waypoints_len == 0) return 1;	

	size_t total_distance = 0;
	size_t current_index = waypoint_to_index('r');
	char next_waypoint;
	for (int i = 0; i < waypoints_len; i++) {
		next_waypoint = waypoints_buf[i];
		size_t next_index = waypoint_to_index(next_waypoint);
		total_distance += waypoint_distance(next_index, current_index);
		current_index = next_index;
	}
	printf("%ld\n", total_distance);
}
