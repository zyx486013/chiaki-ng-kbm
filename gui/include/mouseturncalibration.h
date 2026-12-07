// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#ifndef CHIAKI_MOUSETURNCALIBRATION_H
#define CHIAKI_MOUSETURNCALIBRATION_H

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

class MouseTurnCalibration
{
	public:
		struct Sample
		{
			int stick_percent;
			double degrees;
		};

		bool SetSamples(const std::vector<Sample> &samples)
		{
			std::vector<Sample> curve{{0, 0.0}};
			int previous_percent = 0;
			int positive_rates = 0;
			for(const auto &sample : samples)
			{
				if(sample.stick_percent <= previous_percent || sample.stick_percent > 100
					|| !std::isfinite(sample.degrees) || sample.degrees < curve.back().degrees)
					return false;
				previous_percent = sample.stick_percent;

				// Start at the largest stick value that still gives zero rotation.
				if(sample.degrees == 0.0)
					curve.front() = sample;
				else
				{
					if(sample.degrees > curve.back().degrees)
						++positive_rates;
					curve.push_back(sample);
				}
			}
			if(positive_rates < 2)
				return false;

			// Continue above the last measured point using the last measured slope.
			// A measured plateau caps the rate at the smallest stick value that reaches it.
			const auto &last = curve.back();
			const auto &before = curve[curve.size() - 2];
			if(last.stick_percent < 100 && last.degrees > before.degrees)
			{
				const double slope = (last.degrees - before.degrees) / (last.stick_percent - before.stick_percent);
				const double full = last.degrees + slope * (100 - last.stick_percent);
				if(!std::isfinite(full))
					return false;
				curve.push_back({100, full});
			}
			curve_ = std::move(curve);
			return true;
		}

		bool HasSamples() const { return !curve_.empty(); }

		double StickForRate(double rate) const
		{
			if(!(rate > 0.0) || !HasSamples())
				return 0.0;
			const double degrees = std::min(rate, 1.0) * curve_.back().degrees;
			const auto high = std::lower_bound(curve_.begin() + 1, curve_.end(), degrees,
				[](const Sample &point, double angle) { return point.degrees < angle; });
			const auto &low = *(high - 1);
			const double fraction = (degrees - low.degrees) / (high->degrees - low.degrees);
			return (low.stick_percent + fraction * (high->stick_percent - low.stick_percent)) / 100.0;
		}

	private:
		std::vector<Sample> curve_;
};

#endif
