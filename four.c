#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SLIDES 50

typedef struct {
    int x1, y1, x2, y2;
} Slide;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    Slide slides[MAX_SLIDES];
    for (int i = 0; i < n; i++) {
        scanf("%d %d %d %d", &slides[i].x1, &slides[i].y1, &slides[i].x2, &slides[i].y2);
    }

    double cx, cy;
    long long energy;
    scanf("%lf %lf %lld", &cx, &cy, &energy);

    while (cx > 0) {
        int landed_on_slide = 0;
        int active_slide = -1;

        // Check if the current position is on any slide
        for (int i = 0; i < n; i++) {
            // Check if point (cx, cy) lies on the segment i
            double min_x = fmin(slides[i].x1, slides[i].x2);
            double max_x = fmax(slides[i].x1, slides[i].x2);
            double min_y = fmin(slides[i].y1, slides[i].y2);
            double max_y = fmax(slides[i].y1, slides[i].y2);

            if (cx >= min_x && cx <= max_x && cy >= min_y && cy <= max_y) {
                // Verify line equation for 45-degree slope: y - y1 = ±(x - x1)
                if (abs((int)(cy - slides[i].y1)) == abs((int)(cx - slides[i].x1))) {
                    active_slide = i;
                    landed_on_slide = 1;
                    break;
                }
            }
        }

        if (!landed_on_slide) {
            // Gravity pulls straight down (decrement y until we hit a slide or ground x = 0)
            // Find the highest slide directly below current (cx, cy)
            double next_y = 0; // Ground is x = 0, but y can drop. Wait, gravity pulls along same x.
            // Let's find the nearest slide intersection downwards at x = cx
            int hit_slide = 0;
            double target_y = -1;

            for (int i = 0; i < n; i++) {
                double min_x = fmin(slides[i].x1, slides[i].x2);
                double max_x = fmax(slides[i].x1, slides[i].x2);
                if (cx >= min_x && cx <= max_x) {
                    // Find y on this slide at x = cx
                    double y_on_slide = slides[i].y1 + (cx - slides[i].x1) * ((double)(slides[i].y2 - slides[i].y1) / (slides[i].x2 - slides[i].x1));
                    if (y_on_slide < cy && y_on_slide > target_y) {
                        target_y = y_on_slide;
                        hit_slide = 1;
                    }
                }
            }

            if (hit_slide) {
                cy = target_y;
            } else {
                // Falls all the way down to ground (x = 0 line equivalent or bottom)
                // Based on problem, ball stops when x = 0 or reaches bottom. 
                // Let's stop at x = 0 or lowest bound.
                break;
            }
        } else {
            // Slide along the active slide downward
            // Determine direction of slide (downward and inward/outward)
            Slide s = slides[active_slide];
            int dx = (s.x2 > s.x1) ? 1 : -1;
            int dy = (s.y2 > s.y1) ? 1 : -1;

            // If slope goes down, follow it unit by unit or find endpoint
            // Each unit distance slide costs 1 energy.
            // Let's simulate step-by-step along the slide vector
            while (energy > 0) {
                // Move 1 unit along the diagonal slide
                cx += dx;
                cy += dy;
                energy -= 1;

                // Check if we reached the end of the current slide segment
                if ((cx == s.x1 && cy == s.y1) || (cx == s.x2 && cy == s.y2)) {
                    break;
                }
            }

            if (energy <= 0 && cx > 0) {
                // Out of energy, get stuck and unlock by spending x * y energy
                long long unlock_cost = (long long)cx * (long long)cy;
                if (energy < 0) {
                    // Adjust if energy went negative
                    unlock_cost += (-energy); 
                }
                energy = 0; // Reset or deduct
                // After unlocking, continues sliding if available or drops
            }
        }

        if (cx <= 0) break;
    }

    printf("%d %d\n", (int)cx, (int)cy);
    return 0;
}