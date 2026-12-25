#include <X11/Xlib.h>
#include <string.h>

int main(void) {
    Display *dpy = XOpenDisplay(NULL);
    if (!dpy) return 1;

    int screen = DefaultScreen(dpy);
    Window win = XCreateSimpleWindow(
        dpy, RootWindow(dpy, screen),
        100, 100, 300, 150, 1,
        BlackPixel(dpy, screen),
        WhitePixel(dpy, screen)
    );

    // Window title, close-button protocol, events, and mapping
    XStoreName(dpy, win, "Hello World X11");
    Atom wm_delete = XInternAtom(dpy, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(dpy, win, &wm_delete, 1);

    XSelectInput(dpy, win, ExposureMask | KeyPressMask);
    XMapWindow(dpy, win);

    // Create Graphics Context for text drawing
    GC gc = XCreateGC(dpy, win, 0, NULL);
    XSetForeground(dpy, gc, BlackPixel(dpy, screen));

    const char *msg = "Hello, World!";
    XEvent ev;
    int running = 1;

    while (running) {
        XNextEvent(dpy, &ev);

        if (ev.type == Expose && ev.xexpose.count == 0) {
            // Draw "Hello, World!" at (x=100, y=80)
            XDrawString(dpy, win, gc, 100, 80, msg, strlen(msg));
        } else if (ev.type == KeyPress) {
            running = 0;
        } else if (ev.type == ClientMessage && (Atom)ev.xclient.data.l[0] == wm_delete) {
            running = 0;
        }
    }

    XFreeGC(dpy, gc);
    XDestroyWindow(dpy, win);
    XCloseDisplay(dpy);
    return 0;
}
