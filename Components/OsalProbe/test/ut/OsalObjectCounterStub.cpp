// ======================================================================
// \title  OsalObjectCounterStub.cpp
// \brief  Unit test stand-in for OsalObjectCounter.cpp: fixed counts, no OSAL
// ======================================================================
#include "Components/OsalProbe/OsalProbe.hpp"

namespace FPrimeApp {

void countOsalObjects(OsalProbe_OsalObjectCounts& counts) {
    counts.set(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
}

}  // namespace FPrimeApp
