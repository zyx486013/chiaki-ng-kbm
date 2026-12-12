#include "mouseaimresponse.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <random>

int main()
{
	for(int period : {1, 2, 3, 4})
	{
		MouseAimResponse axis;
		double sum = 0;
		for(int i = 0; i < period * 100; ++i)
		{
			const int count = i % period == 0;
			const double out = axis.Advance(count, count / 4.0, 4);
			if(!i) assert(out == 1);
			if(i >= period) assert(std::abs(out - 1.0 / period) < 1e-9);
			sum += out;
		}
		assert(std::abs(sum - 100) < 1e-9);
		assert(axis.Advance(0, 0, 4) == 0);
		std::printf("%d ms: steady %.4f counts/tick, sum %.1f\n", period * 4, 1.0 / period, sum);
	}
	MouseAimResponse axis;
	assert(axis.Advance(1, .25, 4) == 1);
	for(int i = 0; i < 3; ++i) assert(axis.Advance(0, 0, 4) == 0);
	assert(axis.Advance(1, .25, 4) == .25);
	auto stop = axis;
	for(int i = 0; i < 3; ++i) assert(stop.Advance(0, 0, 4) == .25);
	assert(stop.Advance(0, 0, 4) == 0);
	assert(axis.Advance(-1, .25, 4) == -1);
	assert(axis.Advance(-3, .75, 4) == -3);
	assert(axis.Advance(0, 0, 4) == 0);
	// Exercise 3-5 ms scheduler jitter and verify conservation after stopping.
	std::mt19937 random(123);
	for(int period : {8, 12, 16, 20, 24})
	{
		MouseAimResponse sample;
		int now = 0, next = 0, zeros = 0, total = 0;
		double sum = 0;
		for(int i = 0; i < 10000; ++i)
		{
			const int dt = 3 + random() % 3;
			now += dt;
			const int count = now >= next;
			if(count)
			{
				++total;
				next += period;
			}
			const double out = sample.Advance(count, count / std::max(4.0, double(dt)), dt);
			assert(std::isfinite(out) && out >= 0);
			sum += out;
			if(out == 0) ++zeros;
		}
		for(int i = 0; i < 4; ++i) sum += sample.Advance(0, 0, 4);
		assert(std::abs(sum - total) < 1e-7);
		if(period <= 16) assert(zeros < 500);
		std::printf("%d ms: %d empty ticks / 10000\n", period, zeros);
	}
	MouseScopeToggle scope;
	scope.Update(false, true);
	assert(!scope.active);
	scope.Update(true, false);
	scope.Update(true, true);
	scope.Update(true, true);
	assert(scope.active);
	scope.Update(true, false);
	scope.Update(true, true);
	assert(!scope.active);
	scope.Update(true, false);
	scope.Update(true, true);
	scope.Update(false, false);
	assert(!scope.active);
}
