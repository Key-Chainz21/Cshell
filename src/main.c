#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>

//TODO: command parsing
//
typedef struct commands{
  char* aCommands[];
}COMMANDS;

void setCommands(char** commands, size_t lenCommandArr, COMMANDS* commands_t){
  //Get size of array of commands 
  printf("Length of command array: %lu\n", lenCommandArr);
  if(lenCommandArr >= 1){
    for(int i = 0;i < lenCommandArr;i++){
      size_t len = strlen(commands[i]);
      commands_t->aCommands[i] = malloc(len + 1);
      strcpy(commands_t->aCommands[i], commands[i]);
      printf("String [%s] copied successfully\n", commands_t->aCommands[i]);
    }
  }

}

typedef struct config{
  //TODO: what would we like to configurate?

}config_t;

typedef struct shell{
  config_t config;
  COMMANDS* sCommand_t;
}SHELL;

void read_config(FILE* configFile){

}
//Get shell input 
void get_input(char* buf, size_t buf_size){
  char hostname[512];
  int uid = geteuid();
  struct passwd* pd = getpwuid(uid);
  char* username = pd->pw_name;
  gethostname(hostname, sizeof(hostname));

  printf("%s@%s> ", username, hostname);
  if(fgets(buf, buf_size, stdin) == NULL){
    fprintf(stderr, "Error getting input\n");
    return;
  }
  buf[strcspn(buf, "\n")] = '\0';

}

void parseInput(char* buf, size_t szCommandArr, COMMANDS* sCommand_t) {

  for(int i = 0; i < szCommandArr; i++){
    if(strcmp(buf, sCommand_t->aCommands[i]) == 0){//Check if buffer matches anything in our commands list
      if(strcmp(buf, "whoami") == 0){
        int uid = geteuid();
        struct passwd* pd = getpwuid(uid);
        char* username = pd->pw_name;
        printf("%s\n", username);
      }
      else if(strcmp(buf, "gethostname") == 0){
        char hostname[512];
        gethostname(hostname, sizeof(hostname));
        printf("%s\n", hostname);
      }
      break;
    }
  }
}
int main(){
  //TODO: search for config file in specific place
  // read_config();
  char* commands[] = {"whoami", "gethostname"};
  size_t szCommandList = sizeof(commands) / sizeof(commands[0]);
  COMMANDS* commands_t = (COMMANDS*)malloc(sizeof(COMMANDS) + szCommandList * sizeof(char*));
  setCommands(commands, szCommandList, commands_t);
  while(1){
    char buf[1024];
    get_input(buf, sizeof(buf));
    parseInput(buf, szCommandList, commands_t);
  }
  return 0;
}
