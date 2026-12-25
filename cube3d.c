#include <X11/Xlib.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct { float x, y, z; } Vec3;
typedef struct { int x, y; } Point2D;

// Cube vertices centered at origin
Vec3 vertices[8] = {
    {-1, -1, -1}, { 1, -1, -1}, { 1,  1, -1}, {-1,  1, -1},
    {-1, -1,  1}, { 1, -1,  1}, { 1,  1,  1}, {-1,  1,  1}
};

// Edges connecting the vertices
int edges[12][2] = {
    {0, 1}, {1, 2}, {2, 3}, {3, 0}, // Back face
    {4, 5}, {5, 6}, {6, 7}, {7, 4}, // Front face
    {0, 4}, {1, 5}, {2, 6}, {3, 7}  // Connecting lines
};

// Rotate in 3D and project onto 2D screen coordinates
Point2D project(Vec3 v, float ax, float ay, float az) {
    // Rotate X
    float y1 = v.y * cosf(ax) - v.z * sinf(ax);
    float z1 = v.y * sinf(ax) + v.z * cosf(ax);
    // Rotate Y
    float x2 = v.x * cosf(ay) + z1 * sinf(ay);
    float z2 = -v.x * sinf(ay) + z1 * cosf(ay);
    // Rotate Z
    float x3 = x2 * cosf(az) - y1 * sinf(az);
    float y3 = x2 * sinf(az) + y1 * cosf(az);

    // Perspective projection
    float fov = 400.0f;
    float viewer_distance = 4.0f;
    float z = z2 + viewer_distance;

    Point2D p;
    p.x = (int)((x3 * fov) / z + WIDTH / 2);
    p.y = (int)((y3 * fov) / z + HEIGHT / 2);
    return p;
}

int main(void) {
    Display *dpy = XOpenDisplay(NULL);
    if (!dpy) {
        fprintf(stderr, "Cannot open X display\n");
        return 1;
    }

    int screen = DefaultScreen(dpy);
    unsigned long black = BlackPixel(dpy, screen);
    unsigned long white = WhitePixel(dpy, screen);

    Window win = XCreateSimpleWindow(
        dpy, RootWindow(dpy, screen),
        100, 100, WIDTH, HEIGHT, 1, white, black
    );

    // Allow window close button (WM_DELETE_WINDOW) to exit cleanly
    Atom wmDelete = XInternAtom(dpy, "WM_DELETE_WINDOW", False);
    XSetWMProtocols(dpy, win, &wmDelete, 1);
    XSelectInput(dpy, win, KeyPressMask);
    XMapWindow(dpy, win);

    // Off-screen buffer (Pixmap) for flicker-free rendering
    Pixmap backbuffer = XCreatePixmap(dpy, win, WIDTH, HEIGHT, DefaultDepth(dpy, screen));
    GC gc = XCreateGC(dpy, win, 0, NULL);

    float angle = 0.0f;
    int running = 1;

    while (running) {
        // Non-blocking event loop
        while (XPending(dpy)) {
            XEvent ev;
            XNextEvent(dpy, &ev);
            if (ev.type == KeyPress || ev.type == ClientMessage) {
                running = 0;
            }
        }

        // 1. Clear backbuffer
        XSetForeground(dpy, gc, black);
        XFillRectangle(dpy, backbuffer, gc, 0, 0, WIDTH, HEIGHT);

        // 2. Project vertices
        Point2D projected[8];
        for (int i = 0; i < 8; i++) {
            projected[i] = project(vertices[i], angle, angle * 0.7f, angle * 0.3f);
        }

        // 3. Draw wireframe edges onto backbuffer
        XSetForeground(dpy, gc, white);
        for (int i = 0; i < 12; i++) {
            Point2D p1 = projected[edges[i][0]];
            Point2D p2 = projected[edges[i][1]];
            XDrawLine(dpy, backbuffer, gc, p1.x, p1.y, p2.x, p2.y);
        }

        // 4. Swap buffers (copy backbuffer to visible window)
        XCopyArea(dpy, backbuffer, win, gc, 0, 0, WIDTH, HEIGHT, 0, 0);
        XFlush(dpy);

        angle += 0.03f;
        usleep(16000); // ~60 FPS
    }

    XFreePixmap(dpy, backbuffer);
    XFreeGC(dpy, gc);
    XDestroyWindow(dpy, win);
    XCloseDisplay(dpy);
    return 0;
}
