#include "hash_table.h"

t_item *create_hash_item(const char *k, const char *v) {
  t_item *node = malloc(sizeof(t_item));
  if (!node)
    return (NULL);
  node->key = strdup(k);
  node->value = strdup(v);
  return (node);
}

HashTable *create_hash_table(void) {
  HashTable *ht = malloc(sizeof(HashTable));
  if (!ht)
    return (NULL);
  ht->size = 64;
  ht->count = 0;
  ht->items = calloc((size_t)ht->size, sizeof(t_item *));
  return (ht);
}

void delete_item(t_item *node) {
  free(node->key);
  free(node->value);
  free(node);
}

void clear_table(HashTable *ht) {
  t_item *node;
  for (int i = 0; i < ht->count; i++) {
    node = ht->items[i];
    free(node);
  }
  free(ht);
}

int ht_hash(const char *s, const int a, const int m) {
  long hash = 0;
  const size_t s_len = strlen(s);
  for (size_t i = 0; i < s_len; i++) {
    hash = hash * a + (unsigned char)s[i];
    hash = hash % m;
  }
  return (int)hash;
}

int handle_collision(const char *s, const int num_buckets, const int attempt) {
  const int hash_a = ht_hash(s, HASH_PRIME_1, num_buckets);
  const int hash_b = ht_hash(s, HASH_PRIME_2, num_buckets);
  return ((hash_a + (attempt * (hash_b + 1))) % num_buckets);
}
