#ifndef PORTER_H
#define PORTER_H

#ifdef __cplusplus
extern "C" {
#endif

/* 
   The stem function takes a char array 'p', a starting index 'i' (usually 0), 
   and an ending index 'j' (length - 1). It returns the new ending index.
*/
int stem(char * p, int i, int j);

#ifdef __cplusplus
}
#endif

#endif /* PORTER_H */