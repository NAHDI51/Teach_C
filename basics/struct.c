#include <stdio.h>

struct courseDetails {
  char courseName[100];
  char courseTitle[10];
};
typedef struct courseDetails CourseDetails;


// new datatype: variable container
struct course {
  // YOU CAN ONLY DEFINE VARIABLES
  // member variable
  CourseDetails details;  // nested struct
  int marks;
  int code;
  char studentName[100];
};
// typedef datatype_name newname
typedef struct course Course;

void printCourse(Course user, char name[]) {
  printf("DETAILS OF %s\n", name);
  printf("%s%s%d \n%d",
          user.details.courseName,
          user.details.courseTitle,
          user.code, 
          user.marks);
}

int main() {
  // infeasible
  // char courseNameNahdi[100];
  // char courseTitleNahdi[10];
  // int marksNahdi;
  // int codeNahdi;

  // char courseNameSuhayel[100];
  // char courseTitleSuhayel[10];
  // int marksSuhayel;
  // int codeSuhayel;

  // Course students[10];  // 10 jon student
  // for(int i = )

  Course Nahdi, Suhayel;

  Nahdi.marks = 85;
  Suhayel.marks = 91;
  Nahdi.code = 2348;
  Suhayel.code = 2658;

  printf("Enter Nahdi's course Name: ");
  fgets(Nahdi.details.courseName, 100, stdin);
  
  printf("Enter Nahdi's course title: ");
  fgets(Nahdi.details.courseTitle, 10, stdin);

  printf("Enter Suhayel's course name: ");
  fgets(Suhayel.details.courseName, 100, stdin);

  printf("Enter Suhayel's course title: ");
  fgets(Suhayel.details.courseTitle, 10, stdin);

  // printf("DETAILS OF SUHAYEL\n");
  // printf("%s%s%d \n%d", 
  //         Suhayel.courseName,
  //         Suhayel.courseTitle,
  //         Suhayel.code,
  //         Suhayel.marks);
  
  // printf("\n");
  // printf("DETAILS OF NAHDI\n");
  // printf("%s%s%d \n%d",
  //         Nahdi.courseName,
  //         Nahdi.courseTitle,
  //         Nahdi.code, 
  //         Nahdi.marks);

  printCourse(Suhayel, "Suhayel");
  printCourse(Nahdi, "Nahdi");
}