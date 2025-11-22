#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <string>
#include <iomanip>
#include <sstream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Sky gradient
void drawSkyGradient(int left, int top, int right, int bottom,
                     int r1, int g1, int b1,
                     int r2, int g2, int b2)
{
    int height = bottom - top;
    for (int i = 0; i < height; i++) {
        double t = (double)i / height;
        int r = (int)((1 - t) * r1 + t * r2);
        int g = (int)((1 - t) * g1 + t * g2);
        int b = (int)((1 - t) * b1 + t * b2);
        setcolor(COLOR(r, g, b));
        line(left, top + i, right, top + i);
    }
}

// Sun
void drawSun(int x, int y) {
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(x, y, 40, 40);
}

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    int width = getmaxx();
    int height = getmaxy();
    int horizonY = height * 2 / 3;
    int cx = width / 2;
    int cy = horizonY + 120;     // center of sun's circular path
    int radius = width / 2 + 40;

    int page = 0;
    double t = 0.0; // 0 → 1 represents full 24h simulated day

    while (true) {
        setactivepage(page);
        cleardevice();

        // Increase time
        t += 0.0015;
        if (t > 1.0) t = 0.0;

        // Convert t to 24-hour time
        double hours = t * 24.0;
        int hr = (int)hours;
        int min = (int)((hours - hr) * 60);

        // Sun angle (sunrise left → noon top → sunset right)
        double theta = M_PI - (t * M_PI);
        int sunX = cx + (int)(radius * cos(theta));
        int sunY = cy - (int)(radius * sin(theta));

        // DAY–NIGHT BRIGHTNESS CONTROL  
        // t = 0.0 → 0.25  = morning (brightening)
        // t = 0.25 → 0.5 = noon (brightest)
        // t = 0.5 → 0.75 = evening (getting dark)
        // t = 0.75 → 1.0 = night (darkest)

        double brightness;
        if (t < 0.25) brightness = t / 0.25;               // sunrise → bright
        else if (t < 0.5) brightness = 1.0;               // noon (max brightness)
        else if (t < 0.75) brightness = 1 - ((t - 0.5) / 0.25); // sunset → dark
        else brightness = 0.0;                            // night

        // Interpolate sky colors using brightness
        int dayR = 135, dayG = 206, dayB = 250;   // light blue
        int nightR = 10,  nightG = 10, nightB = 30; // dark blue-black

        int topR = (int)(nightR + brightness * (dayR - nightR));
        int topG = (int)(nightG + brightness * (dayG - nightG));
        int topB = (int)(nightB + brightness * (dayB - nightB));

        int botR = (int)(nightR + brightness * (255 - nightR));
        int botG = (int)(nightG + brightness * (170 - nightG));
        int botB = (int)(nightB + brightness * (100 - nightB));

        drawSkyGradient(0, 0, width, horizonY, topR, topG, topB, botR, botG, botB);

        // Ground
        setfillstyle(SOLID_FILL, COLOR(20, 100, 40));
        bar(0, horizonY, width, height);

        // Draw sun only when above horizon
        if (sunY < horizonY)
            drawSun(sunX, sunY);

        // Clock display
        std::ostringstream oss;
        oss << "Time: " << std::setw(2) << std::setfill('0') << hr << ":"
                        << std::setw(2) << std::setfill('0') << min;

        setcolor(WHITE);
        outtextxy(10, 10, (char*)oss.str().c_str());
        outtextxy(10, 30, "Press ESC to exit");

        // Page flip
        setvisualpage(page);
        page = 1 - page;

        delay(20);

        if (kbhit() && getch() == 27)
            break;
    }

    closegraph();
    return 0;
}
