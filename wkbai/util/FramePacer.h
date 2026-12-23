// wkbai - the frame rate limit ("fpsLimit" in wkconfig.json, Options > System)
// Licensed under the GNU General Public License 3

#pragma once

#include <cstdint>

// Spaces the frames evenly at the limit. The renderer asks at the end of each frame how long to
// wait: the frames are due on a steady beat, so one that took a little longer is made up for by
// the next. After a frame late by more than one beat (a loading screen, a stall) the beat starts
// anew: no burst of frames above the limit to catch up.
struct FramePacer {
	uint64_t due = 0; // when the next frame may end, in ns (0: no beat yet)

	// now: a steady clock in ns; limit: frames per second, 0 = none. The time to wait, in ns
	uint64_t waitNS(uint64_t now, int limit)
	{
		if (limit <= 0) {
			due = 0;
			return 0;
		}
		const uint64_t period = 1000000000ull / (uint64_t)limit;
		if (!due || now > due + period)
			due = now; // (the first frame, or a late one: no wait, the beat from here)
		else if (due > now + period)
			due = now + period; // (the limit raised meanwhile: never longer than one frame)
		const uint64_t wait = due > now ? due - now : 0;
		due += period;
		return wait;
	}
};
