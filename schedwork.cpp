#ifndef RECCHECK
#include <set>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#endif

#include "schedwork.h"

using namespace std;

static const Worker_T INVALID_ID = (unsigned int)-1;

static bool scheduleHelper(
    const AvailabilityMatrix& avail,
    size_t dailyNeed,
    size_t maxShifts,
    DailySchedule& sched,
    std::vector<size_t>& shiftsUsed,
    size_t day,
    size_t slot
);

bool schedule(
    const AvailabilityMatrix& avail,
    const size_t dailyNeed,
    const size_t maxShifts,
    DailySchedule& sched
)
{
    if(avail.size() == 0U || dailyNeed == 0U){
        return false;
    }

    size_t n = avail.size();
    size_t k = avail[0].size();

    sched.clear();
    sched.assign(n, std::vector<Worker_T>(dailyNeed, INVALID_ID));

    std::vector<size_t> shiftsUsed(k, 0);

    if(scheduleHelper(avail, dailyNeed, maxShifts, sched, shiftsUsed, 0, 0)){
        return true;
    }

    return false;
}

static bool scheduleHelper(
    const AvailabilityMatrix& avail,
    size_t dailyNeed,
    size_t maxShifts,
    DailySchedule& sched,
    std::vector<size_t>& shiftsUsed,
    size_t day,
    size_t slot
)
{
    size_t n = avail.size();
    size_t k = avail[0].size();

    if(day == n){
        return true;
    }

    if(slot == dailyNeed){
        return scheduleHelper(avail, dailyNeed, maxShifts, sched, shiftsUsed, day + 1, 0);
    }

    for(size_t w = 0; w < k; ++w){
        if(!avail[day][w]){
            continue;
        }
        if(shiftsUsed[w] >= maxShifts){
            continue;
        }
        if(std::find(sched[day].begin(), sched[day].end(), w) != sched[day].end()){
            continue;
        }

        sched[day][slot] = static_cast<Worker_T>(w);
        shiftsUsed[w]++;

        if(scheduleHelper(avail, dailyNeed, maxShifts, sched, shiftsUsed, day, slot + 1)){
            return true;
        }

        shiftsUsed[w]--;
        sched[day][slot] = INVALID_ID;
    }

    return false;
}
