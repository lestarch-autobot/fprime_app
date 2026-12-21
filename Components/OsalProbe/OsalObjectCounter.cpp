// ======================================================================
// \title  OsalObjectCounter.cpp
// \brief  Counts the OSAL objects in use, for OsalProbe
// ======================================================================
#include "Components/OsalProbe/OsalProbe.hpp"

#include <cstring>

extern "C" {
#include "osapi.h"
}

namespace FPrimeApp {

//! OS_ForEachObjectOfType callback: counts one object
static void count_object(osal_id_t object_id, void* arg) {
    (void)object_id;
    U32* const count = static_cast<U32*>(arg);
    (*count)++;
}

//! \brief number of objects of one OSAL type, of every creator
static U32 count_type(osal_objtype_t type) {
    U32 count = 0;
    // OS_OBJECT_CREATOR_ANY, the undefined ID: its macro is a C compound literal
    osal_id_t any_creator;
    (void)::memset(&any_creator, 0, sizeof(any_creator));
    OS_ForEachObjectOfType(type, any_creator, count_object, &count);
    return count;
}

void countOsalObjects(OsalProbe_OsalObjectCounts& counts) {
    counts.set_tasks(count_type(OS_OBJECT_TYPE_OS_TASK));
    counts.set_queues(count_type(OS_OBJECT_TYPE_OS_QUEUE));
    counts.set_binarySemaphores(count_type(OS_OBJECT_TYPE_OS_BINSEM));
    counts.set_countingSemaphores(count_type(OS_OBJECT_TYPE_OS_COUNTSEM));
    counts.set_mutexes(count_type(OS_OBJECT_TYPE_OS_MUTEX));
    counts.set_conditionVariables(count_type(OS_OBJECT_TYPE_OS_CONDVAR));
    counts.set_streams(count_type(OS_OBJECT_TYPE_OS_STREAM));
    counts.set_directories(count_type(OS_OBJECT_TYPE_OS_DIR));
    counts.set_timeBases(count_type(OS_OBJECT_TYPE_OS_TIMEBASE));
    counts.set_modules(count_type(OS_OBJECT_TYPE_OS_MODULE));
}

}  // namespace FPrimeApp
