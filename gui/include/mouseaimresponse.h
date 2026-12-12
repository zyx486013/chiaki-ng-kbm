// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#ifndef CHIAKI_MOUSEAIMRESPONSE_H
#define CHIAKI_MOUSEAIMRESPONSE_H

#include <algorithm>

class MouseAimResponse
{
	public:
		// Reserve only a fraction of an actual count. Never extrapolate beyond
		// a 12 ms tail. Keep two ticks for one early count after a gap.
		double Advance(double counts, double speed, double dt)
		{
			age_ = std::min(100.0, age_ + dt);
			if(counts != 0.0)
			{
				const int sign = counts > 0 ? 1 : -1;
				const bool restart = direction_ != sign || age_ > 20.0;
				if(restart)
					pending_ = 0.0;
				const double span = !restart && speed <= 0.30 && (counts == 1 || counts == -1)
					? std::clamp(std::max(age_, previous_gap_ > 5.0 ? 8.0 : dt), dt, dt + 12.0) : dt;
				direction_ = sign;
				previous_gap_ = restart ? 0 : age_;
				age_ = 0.0;
				const double first = counts * (dt / span);
				const double output = pending_ + first;
				pending_ = counts - first;
				remaining_ = span - dt;
				return output;
			}
			if(remaining_ <= 0.0)
				return 0.0;
			const double step = std::min(dt, remaining_);
			const double output = pending_ * (step / remaining_);
			pending_ -= output;
			remaining_ -= step;
			return output;
		}

		static double Gain(double speed, double fine_ratio, double tracking_gain)
		{
			// The fine ratio gives way to full tracking gain through the lower aiming speeds.
			constexpr double fine_speed = 0.20;
			constexpr double tracking_speed = 0.65;
			const double t = std::clamp((speed - fine_speed) / (tracking_speed - fine_speed), 0.0, 1.0);
			const double blend = t * t * (3.0 - 2.0 * t);
			return tracking_gain * (fine_ratio + (1.0 - fine_ratio) * blend);
		}

	private:
		double pending_ = 0.0;
		double remaining_ = 0.0;
		double previous_gap_ = 0.0;
		double age_ = 0.0;
		int direction_ = 0;
};

class MouseScopeToggle
{
	public:
		void Update(bool aiming, bool r3)
		{
			if(!aiming)
				active = false;
			else if(r3 && !held)
				active = !active;
			held = r3;
		}
		bool active = false;
	private:
		bool held = false;
};

#endif
