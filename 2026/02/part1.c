#include <stdio.h>

#define WAYPOINTS_MAX 1024
#define WAYPOINTS_COUNT 6

size_t waypoint_to_index(char waypoint) {
	switch (waypoint) {
		case 'r': return 0;
		case 'o': return 1;
		case 'y': return 2;
		case 'g': return 3;
		case 'b': return 4;
		case 'v': return 5;
		default: return 0;
	}
}

int main() {
	char waypoints_buf[WAYPOINTS_MAX];
	
	FILE *fp = fopen("./input", "r");
	if (fgets(waypoints_buf, WAYPOINTS_MAX, fp) == NULL) return 1;
	fclose(fp);

	size_t total_distance = 0;
	size_t current_index = waypoint_to_index('r');
	char next_waypoint;
	for (int i = 0; (next_waypoint = waypoints_buf[i]) != '\n' && next_waypoint != '\0'; i++) {
		size_t next_index = waypoint_to_index(next_waypoint);
		int distance = next_index - current_index;
		if (distance <= 0) distance += WAYPOINTS_COUNT;
		total_distance += distance;
		current_index = next_index;
	}
	printf("%ld\n", total_distance);
}
