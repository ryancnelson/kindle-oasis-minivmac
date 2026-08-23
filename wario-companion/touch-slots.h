#ifndef WARIO_TOUCH_SLOTS_H
#define WARIO_TOUCH_SLOTS_H

#include <linux/input.h>

#define WARIO_MAX_TOUCH_SLOTS 16

enum wario_contact_action {
	WARIO_CONTACT_NONE = 0,
	WARIO_CONTACT_DOWN = 1,
	WARIO_CONTACT_UP = 2
};

struct wario_touch_slots {
	int current_slot;
	int primary_slot;
	int active[WARIO_MAX_TOUCH_SLOTS];
	int tracking_seen;
	int blocked_until_all_up;
};

static inline void wario_touch_slots_init(struct wario_touch_slots *s)
{
	int i;
	s->current_slot = 0;
	s->primary_slot = -1;
	s->tracking_seen = 0;
	s->blocked_until_all_up = 0;
	for (i = 0; i < WARIO_MAX_TOUCH_SLOTS; ++i) s->active[i] = 0;
}

static inline int wario_any_touch_active(const struct wario_touch_slots *s)
{
	int i;
	for (i = 0; i < WARIO_MAX_TOUCH_SLOTS; ++i)
		if (s->active[i]) return 1;
	return 0;
}

static inline enum wario_contact_action wario_touch_slots_event(
	struct wario_touch_slots *s, const struct input_event *ev)
{
	int slot;
	if (ev->type == EV_ABS && ev->code == ABS_MT_SLOT) {
		if (ev->value >= 0 && ev->value < WARIO_MAX_TOUCH_SLOTS)
			s->current_slot = ev->value;
		return WARIO_CONTACT_NONE;
	}
	if (ev->type == EV_ABS && ev->code == ABS_MT_TRACKING_ID) {
		s->tracking_seen = 1;
		slot = s->current_slot;
		if (slot < 0 || slot >= WARIO_MAX_TOUCH_SLOTS)
			return WARIO_CONTACT_NONE;
		if (ev->value >= 0) {
			s->active[slot] = 1;
			if (s->primary_slot < 0 && !s->blocked_until_all_up) {
				s->primary_slot = slot;
				return WARIO_CONTACT_DOWN;
			}
		} else {
			s->active[slot] = 0;
			if (slot == s->primary_slot) {
				s->primary_slot = -1;
				s->blocked_until_all_up = wario_any_touch_active(s);
				return WARIO_CONTACT_UP;
			}
			if (!wario_any_touch_active(s))
				s->blocked_until_all_up = 0;
		}
		return WARIO_CONTACT_NONE;
	}
	/* Older single-touch devices may only expose BTN_TOUCH. Once an MT
	 * tracking stream is observed, ignore BTN_TOUCH to avoid duplicate edges. */
	if (!s->tracking_seen && ev->type == EV_KEY && ev->code == BTN_TOUCH)
		return ev->value ? WARIO_CONTACT_DOWN : WARIO_CONTACT_UP;
	return WARIO_CONTACT_NONE;
}

#endif
