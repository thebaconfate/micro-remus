#ifndef LOCATION_H
#define LOCATION_H

#include <stddef.h>
typedef enum LocationTag { LOC_I, LOC_D, LOC_R, LOC_O } LocationTag;

typedef struct Location {
  LocationTag location_type;
  size_t index;
} Location;

#endif
