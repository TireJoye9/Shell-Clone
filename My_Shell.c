//Tirenioluwa Aruwajoye
//24388243
//Tirenioluwa.aruwajoye@ucdconnect.ie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> 
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <fcntl.h>    
#include <signal.h>
#include "redirect.h"

void remove_new_line(char *string);
int read_terminal(char * arguments, char**list_of_args, size_t buffer_size);
void date_format();
int call_child(char**list_of_args);
char *outfile = NULL;  



int main(int argv, char **argc)
{
  char *arguments = NULL;
  char **list_of_args = malloc(sizeof(char*)); // initial allocation for args array
  size_t buffer_size = 100;

  while (1) // keep shell running until EOF
  {
    signal(SIGINT , SIG_IGN); // ignore Ctrl+C in parent
    read_terminal(arguments, list_of_args,buffer_size); // read and parse input
    call_child(list_of_args); // execute the command
  }

  return 0;
}

// replaces trailing newline with null terminator
void remove_new_line(char *string)
{
  string[strcspn(string, "\n")] = '\0';
}

// prints current date and time in [dd/mm hh:mm] format
void date_format()
{
  time_t current_time;
  current_time = time(NULL);
  struct tm *tm_local = localtime(&current_time);
  printf("[%d/%d %d:%d]", tm_local->tm_mday, tm_local->tm_mon, tm_local->tm_hour,tm_local->tm_min);
}

int call_child(char**list_of_args)
{ 
  pid_t child_pid;
  child_pid = fork(); // create child process
    if (child_pid == 0) // child process
    {
      if (outfile != NULL) {
          apply_redirect(outfile); // wire stdout to file before exec
      }

      if (strcasecmp(list_of_args[0],"ls") == 0)
      {
        execvp("ls", list_of_args); // replace child with ls
        printf("Error\n");
      }
      else if (strcasecmp(list_of_args[0],"date") == 0)
      {
        execvp("date", list_of_args);
        printf("Error\n");;
      }
      else if (strcasecmp(list_of_args[0],"mkdir") == 0)
      {
        execvp("mkdir", list_of_args);
        printf("Error\n");
      }
      else if (strcasecmp(list_of_args[0],"pwd") == 0)
      {
        execvp("pwd", list_of_args);
        printf("Error\n");
      }
      else if (strcasecmp(list_of_args[0],"rm") == 0)
      {
        execvp("rm", list_of_args);
        printf("Error\n");
      }
      else if (strcasecmp(list_of_args[0],"cd") == 0)
      {
        if (chdir(list_of_args[1]) != 0) // change directory in child
            perror("chdir() failed,");
      }
      else if (strcasecmp(list_of_args[0],"echo") == 0)
      {
        execvp("echo", list_of_args);
        printf("Error\n");
      }
      else if (strcasecmp(list_of_args[0],"cat") == 0)
      {
        execvp("cat", list_of_args);
        printf("Error\n");
      }
       else if (strcasecmp(list_of_args[0],"touch") == 0)
      {
        execvp("touch", list_of_args);
        printf("Error\n");
      }
      else if (strcasecmp(list_of_args[0],"mv") == 0)
      {
        execvp("mv", list_of_args);
        printf("Error\n");
      }
      else if (strcasecmp(list_of_args[0],"rmdir") == 0)
      {
        execvp("rmdir", list_of_args);
        printf("Error\n");
      }
      else
      {
        printf("Wrong Command\n");
        return -1;
      }
    }
    else // parent process
    {
      wait(NULL); // wait for child to finish
      signal(SIGINT , SIG_DFL); // restore Ctrl+C after command completes
    }
    return 0;
}

int read_terminal(char * arguments, char**list_of_args, size_t buffer_size)
{
    arguments = (char *)malloc(buffer_size * sizeof(char)); // allocate input buffer
    if (arguments == NULL)
    {
      printf("Error allocating memory");
      return -1;
    }
    date_format();
    printf("# ");
    getline(&arguments,&buffer_size,stdin); // read full line from user
    remove_new_line(arguments);
    outfile = parse_redirect(arguments); // check for '>', split line, set global filename

    int count = 0;
    char *temp = strtok(arguments, " "); // split command into tokens
    while (temp != NULL)
    {
      list_of_args[count++] = temp;
      list_of_args = realloc(list_of_args, (count + 1) * sizeof(char *)); // grow args array
      temp = strtok(NULL, " ");
    }
    list_of_args[count] = NULL; // NULL terminate the array
    return 0;
}
