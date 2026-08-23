#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "touch-slots.h"

static enum wario_contact_action event(struct wario_touch_slots *s,
	int type, int code, int value)
{
	struct input_event ev;
	memset(&ev, 0, sizeof(ev));
	ev.type = type; ev.code = code; ev.value = value;
	return wario_touch_slots_event(s, &ev);
}

int main(void)
{
	struct wario_touch_slots s;
	wario_touch_slots_init(&s);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, 10) == WARIO_CONTACT_DOWN);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, -1) == WARIO_CONTACT_UP);

	wario_touch_slots_init(&s);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, 10) == WARIO_CONTACT_DOWN);
	assert(event(&s, EV_ABS, ABS_MT_SLOT, 1) == WARIO_CONTACT_NONE);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, 11) == WARIO_CONTACT_NONE);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, -1) == WARIO_CONTACT_NONE);
	assert(event(&s, EV_ABS, ABS_MT_SLOT, 0) == WARIO_CONTACT_NONE);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, -1) == WARIO_CONTACT_UP);

	wario_touch_slots_init(&s);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, 10) == WARIO_CONTACT_DOWN);
	assert(event(&s, EV_ABS, ABS_MT_SLOT, 1) == WARIO_CONTACT_NONE);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, 11) == WARIO_CONTACT_NONE);
	assert(event(&s, EV_ABS, ABS_MT_SLOT, 0) == WARIO_CONTACT_NONE);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, -1) == WARIO_CONTACT_UP);
	assert(event(&s, EV_ABS, ABS_MT_SLOT, 1) == WARIO_CONTACT_NONE);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, -1) == WARIO_CONTACT_NONE);
	assert(event(&s, EV_ABS, ABS_MT_TRACKING_ID, 12) == WARIO_CONTACT_DOWN);
	puts("TOUCH_SLOTS_TEST=PASS");
	return 0;
}
