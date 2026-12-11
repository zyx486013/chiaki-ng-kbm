// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#ifndef CHIAKI_MOUSEAIMRESPONSE_H
#define CHIAKI_MOUSEAIMRESPONSE_H

#include <algorithm>

class MouseAimResponse
{
	public:
		double Advance(double counts, double speed, double dt)
		{
			if(counts == 0.0)
			{
				idle_ms_ += dt;
				const double due = pending_;
				pending_ = 0.0;
				return due;
			}
			const bool onset = direction_ == 0 || idle_ms_ >= 12.0;
			const bool reversed = (counts > 0 ? 1 : -1) != direction_;
			direction_ = counts > 0 ? 1 : -1;
			idle_ms_ = 0.0;
			if(onset || reversed)
			{
				pending_ = 0.0;
				return counts;
			}
			const double t = std::clamp((speed - 0.25) / 0.50, 0.0, 1.0);
			const double deferred = counts * 0.45 * (1.0 - t * t * (3.0 - 2.0 * t))
				* std::clamp((12.0 - dt) / 8.0, 0.0, 1.0);
			const double output = counts + pending_ - deferred;
			pending_ = deferred;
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
		double idle_ms_ = 0.0;
		int direction_ = 0;
};

#endif
