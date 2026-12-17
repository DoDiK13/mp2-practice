#pragma once
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <iostream>

class TProc {
private:
	double ProcRate;       
	int JobId;             
public:
	TProc(double rate) : ProcRate(rate), JobId(-1) {
		if (rate < 0 || rate > 1) throw std::invalid_argument("Incorrect rate");
	}

	int IsProcBusy(void) const {
		return (JobId != -1) ? 1 : 0;
	}

	int RunNewJob(int NewJobId) {
		if (JobId != -1) return 0;

		JobId = NewJobId;
		return 1;
	}

	int Update() {
		if (JobId == -1) return 0;
		int random_number = rand() % (100 - 1 + 1) + 1;

		if (random_number <= ProcRate*100) {
			JobId = -1; 
			return 1;   
		}
		return 0; 
	}

	int GetJobId() const { return JobId; }
};