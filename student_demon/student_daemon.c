#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<signal.h>
#include<string.h>
#include<time.h>
#include<sys/file.h>
#include<errno.h>

#define PID_FILE "/tmp/student_daemon.pid"
#define PID_LOCK "/tmp/student_daemon.lock"
#define LOG_FILE "/tmp/student_daemon.log"

int lock_fd;

volatile sig_atomic_t running =1;
volatile sig_atomic_t reload_requested=0;

void handler_sigterm(int sig)
{
	running=0;
}
void handler_sighup(int sig)
{
	reload_requested=1;
}
void write_log(const char *message)
{
	FILE *fp;
	time_t now;
	struct tm *timeinfo;
	char timestamp[30];
	fp=fopen(LOG_FILE, "a");
	if(fp==NULL)
	{
		return;
	}
	now=time(NULL);
	timeinfo=localtime(&now);
	strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
	fprintf(fp,"[%s] PID: %d - %s\n", timestamp, getpid(), message);
	fclose(fp);
}
int main()
{
	pid_t pid;
	
	pid=fork();

	if(pid<0)
	{
		perror("Fork failed");
		exit(EXIT_FAILURE);
	
	}
	if(pid>0)
	{
		printf("Parent process is existing\n");
		exit(EXIT_SUCCESS);
	}
	
	if(setsid()<0)
	{
		perror("setsid failed");
		exit(EXIT_FAILURE);
	}
	
	pid=fork();
	if(pid<0)
	{
		perror("Second fork failed");
		exit(EXIT_FAILURE);
	}
	if(pid>0)
	{
		exit(EXIT_SUCCESS);
	}
	
	lock_fd=open(PID_LOCK, O_CREAT | O_RDWR, 0644);
	if(lock_fd<0)
	{
		exit(EXIT_FAILURE);
	}
	
	if(flock(lock_fd, LOCK_EX | LOCK_NB)<0)
	{
		exit(EXIT_FAILURE);
	}

	int pid_fd=open(PID_FILE, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if(pid_fd<0)
	{
		exit(EXIT_FAILURE);
	}
	dprintf(pid_fd,"%d\n",getpid());
	close(pid_fd);

	umask(0);
	
	if(chdir("/")<0)
	{
		perror("chdir failed\n");
		exit(EXIT_FAILURE);
	}
	
	int fd= open("/dev/null",O_RDWR);
	if(fd<0)
	{
		perror("open failed");
		exit(EXIT_FAILURE);
	}
	dup2(fd,STDIN_FILENO);
	dup2(fd,STDOUT_FILENO);
	dup2(fd,STDERR_FILENO);
	if(fd>STDERR_FILENO)
	{
		close(fd);
	}
	struct sigaction sa_term;
	memset(&sa_term, 0, sizeof(sa_term));
	sa_term.sa_handler=handler_sigterm;
	sigemptyset(&sa_term.sa_mask);
	sigaction(SIGTERM, &sa_term, NULL);

	struct sigaction sa_hup;
	memset(&sa_hup, 0, sizeof(sa_hup));
	sa_hup.sa_handler=handler_sighup;
	sigemptyset(&sa_hup.sa_mask);
	sigaction(SIGHUP, &sa_hup, NULL);

	write_log("DAEMON started");
	while(running)
	{
		if(reload_requested)
		{
			reload_requested=0;
			write_log("Reload requested");

		}
		write_log("Daemon is running");
		sleep(5);
	}
	write_log("Daemon is shutting down");
	unlink(PID_FILE);
	flock(lock_fd, LOCK_UN);
	close(lock_fd);
	return 0;
}
