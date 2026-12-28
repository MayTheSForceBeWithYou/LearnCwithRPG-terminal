/*
 * Drill 05 — is this world tile inside the camera's view?
 *
 * WHAT THE FUNCTION ANSWERS
 *   camera_is_on_screen(cam_x, cam_y, world_x, world_y) returns 1 when the
 *   world tile (world_x, world_y) falls inside the rectangle the camera is
 *   currently showing, and 0 otherwise. The renderer will call this for each
 *   NPC or item before drawing it: off-screen things are skipped, not drawn
 *   at a garbage screen position.
 *
 * THE SETUP
 *   (cam_x, cam_y) is the world tile drawn in the top-left corner of the
 *   viewport (the same camera value as in drill 04). The viewport is
 *   VIEW_W tiles wide and VIEW_H tiles tall, so it shows:
 *     columns cam_x, cam_x+1, ..., cam_x + VIEW_W - 1   (VIEW_W columns)
 *     rows    cam_y, cam_y+1, ..., cam_y + VIEW_H - 1   (VIEW_H rows)
 *
 *   With cam_x = 10 and VIEW_W = 20, visible columns are 10..29.
 *   Column 30 is the first column NOT shown. The left edge is included and
 *   the right edge (cam_x + VIEW_W) is excluded: a "half-open" range,
 *   written [cam_x, cam_x + VIEW_W) in math. Same shape as a C loop
 *   `for (x = cam_x; x < cam_x + VIEW_W; x++)`, which visits exactly the
 *   visible columns. The rows work the same way with cam_y and VIEW_H.
 *
 * THE CONDITION, IN MATH NOTATION (not C)
 *   cam_x <= world_x < cam_x + VIEW_W     and
 *   cam_y <= world_y < cam_y + VIEW_H
 *
 *   A chained comparison like that is shorthand from math: "world_x lies
 *   between these two bounds." C has no chained comparisons. You have to
 *   spell each bound as its own comparison and join them with &&:
 *
 *     world_x >= cam_x && world_x < cam_x + VIEW_W
 *
 *   The point must pass all four checks (left, right, top, bottom), so the
 *   whole function is four comparisons joined by &&.
 *
 * WORKED EXAMPLE (cam = (10, 5), view 20 x 10)
 *   Point (29, 14):  29 >= 10, 29 < 30, 14 >= 5, 14 < 15  -> all true  -> 1
 *   Point (30, 5):   30 < 30 is false (one past the right edge)        -> 0
 *
 *   Wrong reading, rejected: "just write it the way the math says"
 *       return cam_x <= world_x < cam_x + VIEW_W;   // compiles, but wrong
 *   C parses this as (cam_x <= world_x) < cam_x + VIEW_W. The left part is
 *   a comparison, which evaluates to the int 0 or 1, and then that 0 or 1
 *   is compared against 30. Since 0 and 1 are both < 30, the whole thing is
 *   always true, so (500, 5) would be reported as on screen. gcc -Wall
 *   warns about this ("comparisons like 'X<=Y<=Z' do not have their
 *   mathematical meaning"); treat that warning as an error.
 *
 *   Second wrong reading: using <= on the right edge
 *   (world_x <= cam_x + VIEW_W) counts column 30 as visible: 21 columns in
 *   a 20-column view. The "one past right edge" check below catches it.
 *
 * YOUR TASK
 *   Turn the declaration of camera_is_on_screen below into a definition so
 *   all six checks in main pass.
 *   Build and run:  make 05_visibility && ./05_visibility
 *
 * CHECK YOURSELF
 *   1. With cam_x = 10, how many distinct world_x values return 1? Why is
 *      that number VIEW_W and not VIEW_W + 1?
 *   2. For an on-screen point, what is world_to_screen(cam_x, world_x)
 *      (drill 04)? What range must the result fall in, and how does that
 *      give you a second, equivalent way to write this test?
 */
#include <stdio.h>

enum { VIEW_W = 20, VIEW_H = 10 };

static int g_failures = 0;

static void check(int cond, const char *msg)
{
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", msg);
        g_failures++;
    }
}

/* TODO: write camera_is_on_screen. Return 1 if (world_x, world_y) is inside
 * the view, else 0: four comparisons joined with &&. */
static int camera_is_on_screen(int cam_x, int cam_y, int world_x, int world_y);


int main(void)
{
    int cx = 10, cy = 5;   /* view shows columns 10..29, rows 5..14 */

    check(camera_is_on_screen(cx, cy, 10, 5) == 1, "top-left corner (10,5) is visible: left/top edges included");
    check(camera_is_on_screen(cx, cy, 29, 14) == 1, "bottom-right corner (29,14) is visible: last column/row = cam + VIEW - 1");
    check(camera_is_on_screen(cx, cy, 30, 5) == 0, "(30,5) is one column past the right edge: cam_x + VIEW_W is excluded");
    check(camera_is_on_screen(cx, cy, 10, 15) == 0, "(10,15) is one row past the bottom edge: cam_y + VIEW_H is excluded");
    check(camera_is_on_screen(cx, cy, 9, 5) == 0, "(9,5) is one column left of the view");
    check(camera_is_on_screen(cx, cy, 10, 4) == 0, "(10,4) is one row above the view");

    if (g_failures) {
        fprintf(stderr, "%d check(s) failed\n", g_failures);
        return 1;
    }
    puts("05_visibility: all checks passed");
    return 0;
}
