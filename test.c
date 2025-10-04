// SPDX-License-Identifier: MIT
// Author:  Giovanni Santini
// Mail:    giovanni.santini@proton.me
// Github:  @San7o

#define MICRO_SERDE_IMPLEMENTATION
#include "micro-serde.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

typedef struct {
  int x;
  unsigned int y;
} Vec2;

typedef struct {
  Vec2 vec;
  char name[10];
} MyType;

int main(void)
{
  assert(ntohl(htonl(69)) == 69);
  MyType my_type_instance = (MyType) {
    .vec = (Vec2) {
      .x = 69,
      .y = 420,
    },
  };
  strcpy(my_type_instance.name, "Test");

  MicroSerdeDef vec2_def[] = {
    MICRO_SERDE_FIELD_INT(Vec2, x),
    MICRO_SERDE_FIELD_UINT(Vec2, y),
  };
  
  MicroSerdeDef my_type_def[] = {
    MICRO_SERDE_FIELD_CUSTOM(MyType, vec, vec2_def),
    MICRO_SERDE_FIELD_STR(MyType, name, 10),
  };

  unsigned int my_type_serialized_len = 100;
  char* my_type_serialized = malloc(my_type_serialized_len);
  assert(micro_serde_serialize(my_type_def,
                               MICRO_SERDE_DEF_LEN(my_type_def),
                               &my_type_instance,
                               my_type_serialized,
                               my_type_serialized_len) > 0);

  MyType my_type_instance2 = {0};
  assert(micro_serde_deserialize(my_type_def,
                                 MICRO_SERDE_DEF_LEN(my_type_def),
                                 &my_type_instance2,
                                 my_type_serialized,
                                 my_type_serialized_len) > 0);

  assert(my_type_instance.vec.x == my_type_instance2.vec.x);
  assert(my_type_instance.vec.y == my_type_instance2.vec.y);
  assert(strcmp(my_type_instance.name, my_type_instance2.name) == 0);

  free(my_type_serialized);

  printf("All OK\n");
  return 0;
}
