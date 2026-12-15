#pragma once
#include <cstdlib>
#include <ctime>
#include <stdexcept>

class TJobStream {
private:
	double JobIntåns; 
	int CurrentJobId;

public:
	TJobStream(double intens) : JobIntåns(intens), CurrentJobId(0) {
		if (intens < 0.0 || intens > 1.0) throw std::invalid_argument("Incorrect intensity");
	}

	int GetNewJob(void) {
		int random_number = rand() % (100 - 1 + 1) + 1;

		if (random_number <= JobIntåns*100) {
			return ++CurrentJobId;
		} 
		else {
			return -1;
		}
	}
};