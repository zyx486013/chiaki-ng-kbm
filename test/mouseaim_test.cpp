#include "mouseaimresponse.h"
#include <cassert>
#include <cmath>
#include <cstdio>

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
