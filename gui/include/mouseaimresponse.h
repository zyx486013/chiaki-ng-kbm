// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#ifndef CHIAKI_MOUSEAIMRESPONSE_H
#define CHIAKI_MOUSEAIMRESPONSE_H

#include <algorithm>

class MouseAimResponse
{
	public:
		double Advance(double counts, bool spread)
		{
			// A new direction should respond immediately, even during a micro-movement.
			if(counts * next_ < 0.0)
				*this = {};

			const double due = next_;
			next_ = last_;
			last_ = 0.0;
			if(!spread)
				return due + counts;

			// Deliver half now and the rest over the next two updates.
			const double second = counts / 3.0;
			next_ += second;
			last_ = counts * 0.5 - second;
			return due + counts * 0.5;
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
		double next_ = 0.0;
		double last_ = 0.0;
};

#endif
