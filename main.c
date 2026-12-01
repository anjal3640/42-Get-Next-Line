#include "get_next_line_bonus.h"
#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>

int main(void){
    int fd1;
    int fd2;
    char *line;

    fd1=open("test1.txt",O_RDONLY);
    fd2=open("test2.txt",O_RDONLY);

    line=get_next_line(fd1);
    printf("FD1:%s",line);
    free (line);

    line=get_next_line(fd2);
    printf("FD2:%s",line);
    free (line);

    line=get_next_line(fd1);
    printf("FD1:%s",line);
    free (line);

    line=get_next_line(fd2);
    printf("FD2:%s",line);
    free (line);

    line=get_next_line(fd1);
    printf("FD1:%s",line);
    free (line);

    close(fd1);
    close(fd2);
}
