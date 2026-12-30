#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdlib.h>
#include <string.h>

#ifndef HASH_PRIME_1
#define HASH_PRIME_1 131
#endif

#ifndef HASH_PRIME_2
#define HASH_PRIME_2 163
#endif

typedef struct item {
  char *key;
  char *value;
} t_item;

typedef struct table {
  size_t size;
  int count;
  t_item **items;
} HashTable;

HashTable *create_hash_table(void);
void clear_table(HashTable *ht);
int ht_hash(const char *s, const int a, const int m);

#endif // HASH_TABLE_H
