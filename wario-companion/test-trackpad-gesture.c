#include <assert.h>
#include <stdio.h>
#include "trackpad-gesture.h"

int main(void)
{
	assert(wario_trackpad_is_tap(0.0, 12.0));
	assert(wario_trackpad_is_tap(12.0, 12.0));
	assert(!wario_trackpad_is_tap(12.1, 12.0));
	puts("TRACKPAD_GESTURE_TEST=PASS");
	return 0;
}
