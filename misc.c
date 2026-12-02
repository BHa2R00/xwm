#include <X11/Xproto.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include "xwm.h"
#include "log.h"

int need_client_tidy = 0;
int ignore_xerror = 0;

void spawn(const char *const cmd[]) {
	ScreenInfo *current_screen = find_current_screen();
	pid_t pid;

	if (current_screen && current_screen->display)
		putenv(current_screen->display);
	if (!(pid = fork())) {
		setsid();
		switch (fork()) {
			case 0:
				/* execvp() does not modify argv, despite its legacy prototype. */
				execvp(cmd[0], (char *const *)(cmd + 1));
				/* fall through */
			default: _exit(0);
		}
	}
	if (pid > 0)
		wait(NULL);
}

void handle_signal(int signo) {
	(void)signo;  /* unused */
	wm_exit = 1;
}

int handle_xerror(Display *dsply, XErrorEvent *e) {
	Client *c;
	(void)dsply;  /* unused */

	if (ignore_xerror) {
		LOG_DEBUG("handle_xerror() ignored an XErrorEvent: %d\n", e->error_code);
		return 0;
	}
	/* If this error actually occurred while setting up the new
	 * window, best let make_new_client() know not to bother */
	if (initialising != None && e->resourceid == initialising) {
		LOG_DEBUG("\t **SAVED?** handle_xerror() caught error %d while initialising\n", e->error_code);
		initialising = None;
		return 0;
	}
	LOG_DEBUG("**ERK** handle_xerror() caught an XErrorEvent: error_code=%d request_code=%d minor_code=%d\n",
			e->error_code, e->request_code, e->minor_code);
	if (e->error_code == BadAccess && e->request_code == X_ChangeWindowAttributes) {
		LOG_ERROR("root window unavailable (maybe another wm is running?)\n");
		exit(1);
	}

	c = find_client(e->resourceid);
	if (c) {
		LOG_DEBUG("\thandle_xerror() : flagging client for removal\n");
		c->remove = 1;
		need_client_tidy = 1;
	}
	return 0;
}

#ifdef BACK_LIGHT
/*void brightness(int ctl)
{
	char* buf=(char *) calloc(3, sizeof(char));
	int b;
	int fd=open(BRIGHTNESS_PATH, O_RDONLY);
	read(fd, buf, 3);
	close(fd);
	fd=open(BRIGHTNESS_PATH, O_WRONLY);
	b=atoi(buf);
	if(ctl)
	{
		if(b <= 0) b=1;
		if(b <= BRIGHTNESS_MAX) b=b*2;
		if(b > BRIGHTNESS_MAX) b=BRIGHTNESS_MAX;
	}
	else
	{
		if(b >= 0) b=b/2;
	}
	sprintf(buf, "%d", b);
	write(fd, buf, sizeof(buf));
	close(fd);
}*/
#endif

