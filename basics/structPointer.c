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

void editNumber(int* a) {
  *a = 5;
}

// Course takeCourseInput(int i) {
//     Course student;
//       // take input
//     printf("Enter %d no student's name: ", i+1);
//     fgets(student.studentName, 100, stdin);

//     printf("Enter %s's course Name: ", student.studentName);
//     fgets(student.details.courseName, 100, stdin);

//     printf("Enter %s's course Title: ", student.studentName);
//     fgets(student.details.courseTitle, 100, stdin);

//     printf("Enter %s's course marks: ", student.studentName);
//     scanf("%d", &student.marks);

//     printf("Enter %s's course code: ", student.studentName);
//     scanf("%d", &student.code);

//     return student;
// }

// bad syntax: (*ptr).value
void takeCourseInput(int i, Course* student) { // pass by reference
    printf("Enter %d no student's name: ", i+1);
    fgets((*student).studentName, 100, stdin);
    
    printf("Enter %s's course Name: ", (*student).studentName);
    fgets((*student).details.courseName, 100, stdin);

    printf("Enter %s's course Title: ", (*student).studentName);
    fgets((*student).details.courseTitle, 100, stdin);

    printf("Enter %s's course marks: ", (*student).studentName);
    scanf("%d", &(*student).marks);

    printf("Enter %s's course code: ", (*student).studentName);
    scanf("%d", &(*student).code);
}

// good syntax
void takeCourseInput(int i, Course* student) { // pass by reference
    printf("Enter %d no student's name: ", i+1);
    fgets(student->studentName, 100, stdin);
    
    printf("Enter %s's course Name: ", student->studentName);
    fgets(student->details.courseName, 100, stdin);

    printf("Enter %s's course Title: ", student->studentName);
    fgets(student->details.courseTitle, 100, stdin);

    printf("Enter %s's course marks: ", student->studentName);
    scanf("%d", &student->marks);

    printf("Enter %s's course code: ", student->studentName);
    scanf("%d", &student->code);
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

  // STRUCT ARRAY
  Course* students = (Course*) malloc(10 * sizeof(Course));  // 10 jon student
  for(int i = 0; i < 10; i++) {
    takeCourseInput(i, &students[i]);
  }

  for(int i = 0; i < 10; i++) {
    printCourse(students[i], students[i].studentName);
  }
}