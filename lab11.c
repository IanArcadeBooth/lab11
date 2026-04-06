/*
 * File: lab11.c
 * Author: Ian Booth
 * Date: 2026/04/06
 * Description: This program uses the PLplot library to draw
 * a graphical representation of an industrial process system.
 * The diagram includes a containment structure, reactor,
 * steam generator, turbine, generator, condenser, and
 * cooling system with directional flow arrows.
 */

#include <stdio.h>
#include <math.h>
#include <plplot/plplot.h>

#define PI 3.14159265358979323846

/*
 * Description: Draws a triangle using 3 points.
 * @param x1: first point x
 * @param y1: first point y
 * @param x2: second point x
 * @param y2: second point y
 * @param x3: third point x
 * @param y3: third point y
 * @return: none
 * side effects: draws a triangle on the plot
 */
void drawTriangle(PLFLT x1, PLFLT y1,
                  PLFLT x2, PLFLT y2,
                  PLFLT x3, PLFLT y3)
{
    PLFLT x[4] = {x1, x2, x3, x1};
    PLFLT y[4] = {y1, y2, y3, y1};
    plline(4, x, y);
}

/*
 * Description: Draws a rectangle using two corner points.
 * @param x1: left x coordinate
 * @param x2: right x coordinate
 * @param y1: bottom y coordinate
 * @param y2: top y coordinate
 * @return: none
 * side effects: draws a rectangle on the plot
 */
void rect(PLFLT x1, PLFLT x2, PLFLT y1, PLFLT y2)
{
    PLFLT x[5] = {x1,x2,x2,x1,x1};
    PLFLT y[5] = {y1,y1,y2,y2,y1};
    plline(5,x,y);
}

/*
 * Description: Draws a straight line between two points.
 * @param x1: starting x coordinate
 * @param y1: starting y coordinate
 * @param x2: ending x coordinate
 * @param y2: ending y coordinate
 * @return: none
 * side effects: draws a line on the plot
 */
void line(PLFLT x1, PLFLT y1, PLFLT x2, PLFLT y2)
{
    PLFLT x[2]={x1,x2};
    PLFLT y[2]={y1,y2};
    plline(2,x,y);
}

/*
 * Description: Draws an ellipse centered at a point.
 * @param xc: center x coordinate
 * @param yc: center y coordinate
 * @param rx: horizontal radius
 * @param ry: vertical radius
 * @return: none
 * side effects: draws an ellipse on the plot
 */
void ellipse(PLFLT xc, PLFLT yc, PLFLT rx, PLFLT ry)
{
    PLFLT x[120], y[120];
    for(int i=0;i<120;i++)
    {
        double a = 2*PI*i/120;
        x[i]=xc+rx*cos(a);
        y[i]=yc+ry*sin(a);
    }
    plline(120,x,y);
}

/*
 * Description: Displays text at a given location.
 * @param x: x coordinate of the text
 * @param y: y coordinate of the text
 * @param t: string to display
 * @return: none
 * side effects: writes text on the plot
 */
void text(PLFLT x, PLFLT y, const char *t)
{
    plptex(x,y,1,0,0.5,t);
}

/*
 * Description: Draws a right-pointing arrow.
 * @param x: starting x coordinate
 * @param y: starting y coordinate
 * @return: none
 * side effects: draws an arrow pointing right
 */
void arrowRight(PLFLT x, PLFLT y)
{
    /* line */
    line(x, y, x+6, y);

    /* triangle head */
    drawTriangle(x+6, y,
                 x+3, y+2,
                 x+3, y-2);
}

/*
 * Description: Draws a left-pointing arrow.
 * @param x: starting x coordinate
 * @param y: starting y coordinate
 * @return: none
 * side effects: draws an arrow pointing left
 */
void arrowLeft(PLFLT x, PLFLT y)
{
    line(x, y, x-6, y);

    drawTriangle(x-6, y,
                 x-3, y+2,
                 x-3, y-2);
}

/*
 * Description: Draws an upward-pointing arrow.
 * @param x: starting x coordinate
 * @param y: starting y coordinate
 * @return: none
 * side effects: draws an arrow pointing up
 */
void arrowUp(PLFLT x, PLFLT y)
{
    line(x, y, x, y+6);

    drawTriangle(x, y+6,
                 x-2, y+3,
                 x+2, y+3);
}

/*
 * Description: Draws a downward-pointing arrow.
 * @param x: starting x coordinate
 * @param y: starting y coordinate
 * @return: none
 * side effects: draws an arrow pointing down
 */
void arrowDown(PLFLT x, PLFLT y)
{
    line(x, y, x, y-6);

    drawTriangle(x, y-6,
                 x-2, y-3,
                 x+2, y-3);
}

/*
 * Description: Main function that initializes PLplot and draws
 * the full industrial process diagram including reactor,
 * turbine, generator, and cooling system.
 * @param: none
 * @return: returns 0 when program completes successfully
 * side effects: opens a graphics window and renders the diagram
 */
int main(void)
{
    plinit();
    plscol0(1, 255,255,255);   // white (for text on black bg)
    plscol0(2, 255,0,0);       // red
    plscol0(4, 0,0,255);       // blue
    plscol0(6, 255,0,255);     // magenta (reactor loop)
    plscol0(7, 255,255,0);     // yellow (pumps)
    plscol0(8, 150,150,150);   // gray
    
    /* WIDER canvas */
    plenv(0,280,0,120,0,0);

    plcol0(1);
    plwidth(1);
    plschr(0,0.75);

    /* ================= LEFT SIDE ================= */
	
    plcol0(8);
    rect(20,95,20,90);
    plcol0(1);
    text(60,93,"CONTAINMENT");
    text(60,86,"STRUCTURE");

	plcol0(6);
    ellipse(50,50,16,18);
    plcol0(1);
    text(50,45,"Reactor");
	
    plcol0(2);
    line(46,68,46,56);
    line(50,70,50,56);
    line(54,68,54,56);
    rect(44,56,57,50);
    plcol0(1);
    text(50,72,"Control Rods");

    plcol0(4);
    rect(70,90,45,70);
    plcol0(1);
    text(80,62,"Steam");
    text(80,57,"Generator");

    plcol0(7);
    ellipse(70,28,4,4);
    plcol0(1);
    text(70,35,"Pump");

    /* internal loop */
    plcol0(6);
    plwidth(3);
    line(30,28,85,28);
    line(30,28,30,40);
    line(30,40,40,40);
    line(85,28,85,52);

    line(62,52,85,52);

    
    /* steam line */
    plcol0(4);
    line(85,65,85,80);
    line(85,80,155,80);
    plwidth(1);
    plcol0(1);
    text(120,85,"Steam Line");
    
    //Arrows
    plcol0(1);
    arrowRight(35,37);
    arrowRight(66,50);
    arrowDown(82, 42);
    arrowLeft(50,25);

    /* ================= MIDDLE ================= */

    plcol0(7);
    ellipse(120,54,4,4);
    plcol0(1);
    text(120,62,"Pump");

    plcol0(4);
    rect(140,165,45,65);
    plcol0(1);
    text(152,48,"Turbine");
    plcol0(8);
    for(int i=0;i<5;i++)
        line(160,62-i*2,145,60-i*2);

    plcol0(7);
    rect(170,200,50,70);
    line(165,55,170,55);
    plcol0(1);
    text(185,60,"Generator");

    plcol0(1);
    text(185,115,"Switchyard");
    plcol0(8);
    drawTriangle(160, 90, 170, 90, 165, 110);
    drawTriangle(170, 85, 180, 85, 175, 105);
    drawTriangle(180, 80, 190, 80, 185, 100);
    plcol0(7);
    line(185,70,185,80);
    line(145,110,165,110);
    line(165,110,175,105);
    line(175,105,185,100);

    plcol0(4);
    rect(135,190,25,45);
    plcol0(1);
    text(158,35,"Condenser");
    plcol0(1);
    line(150,15,150,27);
    text(150,10,"Water");

    /* return loop */
    plcol0(4);
    plwidth(3);
    line(137,27,120,27);
    line(120,27,120,53);
    line(88,53,120,53);
    line(155,80,155,65);
    
    //arrows
    plcol0(1);
    plwidth(1);
    arrowLeft(128, 24);
    arrowLeft(105, 50);
    arrowRight(120, 76);
    arrowUp(150,23);

    /* ================= RIGHT SIDE ================= */

    plcol0(8);
    rect(215,230,65,90);
    rect(235,250,58,83);
    plcol0(1);
    text(240,98,"Cooling");
    text(240,92,"Towers");

    plcol0(4);
    ellipse(260,45,12,5);
    plcol0(1);
    text(260,45,"Reservoir");
	
	//whole big system of tubes and stuff
    plcol0(4);
	plwidth(3);
    line(180,30,180,40);
    line(180,30,255,30);
    line(180,40,230,40);
    line(230,40,230,62);
    line(255,30,255,41);
    line(230,50,255,50);
    line(250,62,260,62);
    line(260,62,260,50);
    line(238,58,238,30);

    line(230,62,235,62);
    
	plwidth(1);
    plcol0(1);
    text(215,25,"Cooling Water");
    
    //arrows
    plcol0(1);
    arrowRight(200,42);
    arrowRight(243,52);
    arrowLeft(200, 32);
    arrowUp(227, 50);
    arrowDown(263, 60);
    arrowDown(258, 38);
    arrowDown(243, 40);

    plend();
    return 0;
}
