#include <malloc.h>
#include <stdio.h>
#include <string.h>

#define LINESIZE 142

int main() {
  FILE *fp = fopen("inputs/day3.txt", "r");
  if (fp == NULL) {
    fprintf(stderr, "File I/O error.");

    return 1;
  }
  fseek(fp, 0, SEEK_END);
  long fsize = ftell(fp);
  rewind(fp);

  char *input = malloc(fsize + 1);
  fread(input, fsize, 1, fp);
  fclose(fp);

  int result1 = 0;

  char *copy_input = input;
  char *tree = copy_input;
  char *nextline = memchr(copy_input, '\n', LINESIZE);
  while (nextline != NULL && nextline + 1 < input + fsize) {
    while ((tree = memchr(tree, '#', LINESIZE - (tree - copy_input) - 1)) != NULL) {
      char *nexttree = tree;
      while ((nexttree = memchr(nexttree + 1, '#', LINESIZE - (nexttree - copy_input) - 1)) != NULL) {
        if ((nexttree - input) + (LINESIZE * (nexttree - tree)) < fsize) {
          if (tree[LINESIZE * (nexttree - tree)] == '#' &&
              nexttree[LINESIZE * (nexttree - tree)] == '#') {
            result1++;
          }
        }
      }
      tree = tree + 1;
    }
    nextline = memchr(copy_input, '\n', LINESIZE);
    copy_input = nextline + 1;
    tree = copy_input;
  }
  printf("%d\n", result1);
  return 0;
}
