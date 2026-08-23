#ifndef WARIO_TRACKPAD_GESTURE_H
#define WARIO_TRACKPAD_GESTURE_H

/* Trackpad motion is hover-only. A contact is a tap only when its total
 * movement remains within the threshold; dragging requires the explicit
 * mouse-down/mouse-up controls. */
static inline int wario_trackpad_is_tap(double movement, double threshold)
{
	return movement <= threshold;
}

#endif
