#include <stdio.h>

struct student {
  int roll;
  char name[100];
};

typedef struct student student;

// similar prototype

// group of homogeneous variable
enum months {
  JAN, FEB, MAR, APR, MAY, JUN, JUL, AUG, SEP, OCT, NOV, DEC
};

// implicitly
// int JAN = 0;
// int FEB = 1;
// int MAR = 2;

enum ERRORS {
  SYNTAX_ERROR,
  LOGICAL_ERROR,
  RUNTIME_ERROR,
  SEGMENTATION_FAULT,
  END_OF_FILE
};

// int SYNTAX_ERROR = 0;
// int LOGICAL_ERROR = 1;
// int RUNTIME_ERROR = 2;
// int SEGMENTATION_FAULT = 3;

int main() {
  // if(JAN == SYNTAX_ERROR) {} // COMICAL

  enum months currentMonth;
  currentMonth = DEC;

  // comparison
  if(OCT <= currentMonth && currentMonth <= DEC) {
    printf("It's fall currently!\n");
  } else if(JAN <= currentMonth && currentMonth <= MAR) {
    printf("It's Winter currently!\n");
  } else if(APR <= currentMonth && currentMonth <= JUN) {
    printf("It's Spring currently\n");
  } else if(JUL <= currentMonth && currentMonth <= SEP) {
    printf("It's summer current.\n");
  }

  enum ERRORS currentError;
  currentError = SYNTAX_ERROR;

  if(currentError == currentMonth) {
    printf("this makes no logical sense.\n");
  } else {
    printf("This makes no logical sense either.\n");
  }

  if(currentMonth == DEC) {
    printf("Current month is december.\n");
  }

  switch(currentError) {
    case SYNTAX_ERROR:  // alternative : case 0 : (that would not look good)
      printf("Syntax error.\n");
      break;

    case LOGICAL_ERROR:
      printf("Logical error.\n");
      break;

    case RUNTIME_ERROR:
      printf("runtime error.\n");
      break;

    case SEGMENTATION_FAULT:
      printf("Segmentation fault\n");
      break;
    
    case END_OF_FILE:
      printf("End of file!\n");
      break;

    default:
      printf("No errors!\n");
  }
}