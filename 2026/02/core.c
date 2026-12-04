#include "core.h"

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

size_t read_waypoints(char *waypoints_buf) {
	FILE *fp = fopen("../inputs/02", "r");
	size_t length;
	fseek(fp, 0, SEEK_END);
	length = ftell(fp);
	fseek(fp, 0, SEEK_SET);
	if (fread(waypoints_buf, sizeof(*waypoints_buf), length, fp) == 0) return 0;
	fclose(fp);
	waypoints_buf[length-1] = '\0';
	if (length > 0) {return length-1;} else {return 0;};
}

int waypoint_distance(size_t next_index, size_t current_index) {
	int distance = next_index - current_index;
	if (distance <= 0) distance += WAYPOINTS_COUNT;
	return distance;
}


