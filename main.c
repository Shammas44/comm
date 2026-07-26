#include <comm/comm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const Except_T Malformed_Json = {"Malformed JSON data"};

void apply(void **x, void *cl) {
  (void)(cl);
  puts(*x);
}

void free_item(void *key, void *value) {
  (void)(key);
  free(value);
}

void do_stuff() {
  static int i = 0;
  if (i != 10) {
    i++;
    do_stuff();
  } else {
    printf("Error on %d\n", i);
    RAISE(Malformed_Json);
  }
}

int main(int argc, char *argv[]) {
  (void)(argv);
  (void)(argc);
  const char *key1 = atom_string("Hello!");
  const char *key2 = atom_string("Hello!");
  char *value = "world";
  key1 == key2 ? puts("equal") : puts("not equal");
  printf("%s\n", key2);
  Table *table1 = table_new(10, NULL, NULL);
  char *prev1 = table_put(table1, key1, value);
  prev1 == NULL ? puts("no previous value") : puts("previous value exists");
  char *prev2 = table_put(table1, key2, value);
  prev2 == NULL ? puts("no previous value") : puts("previous value exists");
  char *value3 = "yo";
  table_put(table1, atom_string("1"), value3);
  table_put(table1, atom_string("2"), "2");
  table_put(table1, atom_string("3"), "3");
  table_put(table1, atom_string("4"), "4");

  int count;
  TableEntry *arr = table_to_array(table1, &count);
  for (int i = 0; i < count; i++) {
    printf("%s → %d → %s\n", (char *)arr[i].key, *(int *)arr[i].value,
           (char *)arr[i].value);
  }

  Table *table2 = table_new(10, NULL, NULL);
  table_put(table2, atom_string("5"), "coucou 5");
  table_put(table2, atom_string("6"), "coucou 6");
  table_put(table2, atom_string("7"), "coucou 7");
  table_put(table2, atom_string("8"), "coucou 8");

  int count2;
  TableEntry *arr2 = table_to_array(table2, &count2);
  for (int i = 0; i < count2; i++) {
    printf("%s → %d → %s\n", (char *)arr2[i].key, *(int *)arr2[i].value,
           (char *)arr2[i].value);
  }

  puts("=======");
  Table *table3 = table_fuse(table1, table2);
  int count3;
  TableEntry *arr3 = table_to_array(table3, &count3);
  for (int i = 0; i < count3; i++) {
    printf("%s → %d → %s\n", (char *)arr3[i].key, *(int *)arr3[i].value,
           (char *)arr3[i].value);
  }

  Table *table4 = table_new(2, NULL, NULL);
  table_put(table2, atom_string("1"), strdup("coucou 1"));
  table_put(table2, atom_string("2"), strdup("coucou 2"));
  table_free(&table4, free_item);

  List p = NULL;
  printf("list: %p\n", p);
  list_push(p, "value1");
  List copy = list_copy(p);
  int len = list_length(p);
  printf("len: %d\n", len);
  list_map(p, apply, NULL);
  list_free(&p);
  list_free(&copy);

  puts("=======");
  Set set = set_new(5, NULL, NULL);
  set_put(set, atom_string("butter"));
  set_put(set, atom_string("milk"));
  int set_len = set_length(set);
  printf("set length: %d\n", set_len);
  int anyButter = set_member(set, atom_string("butter"));
  int anyMilk = set_member(set, atom_string("butter"));
  int anyBread = set_member(set, atom_string("bread"));
  printf("does set contain butter ? %d\n", anyButter);
  printf("does set contain milk ? %d\n", anyMilk);
  printf("does set contain bread ? %d\n", anyBread);

  TRY { do_stuff(); }
  EXCEPT(Malformed_Json) { fprintf(stderr, "Malformed JSON\n"); }
  ELSE { printf("No exception occurred\n"); }
  FINALLY { printf("Always executed\n"); }
  END_TRY;

  return 0;
}
