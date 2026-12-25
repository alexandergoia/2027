#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define pi	3.14159

int X11DrawPoligon(Display *display, Drawable d, GC gc, int centerx, int centery, int R, int N);

int main(void)
{
	Display *display = XOpenDisplay(NULL);
	int screen = DefaultScreen(display);
	Window root = RootWindow(display, screen);

	Window win = XCreateSimpleWindow(display, root, 0, 0, 400, 400, 2,
		BlackPixel(display, screen), WhitePixel(display, screen));


	XStoreName(display, win, "X-Windows");
        Atom wm_delete = XInternAtom(display, "WM_DELETE_WINDOW", False);
        XSetWMProtocols(display, win, &wm_delete, 1);
        XSelectInput(display, win, ExposureMask | KeyPressMask);
        XMapWindow(display, win);
	
	GC gc = XCreateGC(display, root, 0, NULL);
	XSetForeground(display, gc, BlackPixel(display, screen));
	XSetLineAttributes(display, gc, 2, LineSolid, CapRound, JoinRound);

	XFlush(display);
	sleep(2);

	int M;
	for(M = 3; M < 30; M++)
		X11DrawPoligon(display, win, gc, 400/2, 400/2, 150, M);

        XFlush(display);
        
	getchar();
  
	XEvent event;
	XNextEvent(display, &event);	

        XFreeGC(display, gc);
        XDestroyWindow(display, win);
        XCloseDisplay(display);

	return 0;
}

int X11DrawPoligon(Display *display, Drawable d, GC gc, int centerx, int centery, int R, int N)
{
	int k;
	double x, y;
	double x1, y1;
	for(k = 0; k < N; k++)
	{
		x = centerx + R * cos(2 * pi * k / N);
		y = centery + R * sin(2 * pi * k / N);
		
		x1 = centerx + R * cos(2 * pi * (k+1) / N);
		y1 = centery + R * sin(2 * pi * (k+1) / N);

		XDrawLine(display, d, gc, x, y, x1, y1);
	}

	XFlush(display);
	sleep(3);
	XClearWindow(display, d);
}
