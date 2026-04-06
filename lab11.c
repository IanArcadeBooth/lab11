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

void rect(PLFLT x1, PLFLT x2, PLFLT y1, PLFLT y2)
{
    PLFLT x[5] = {x1,x2,x2,x1,x1};
    PLFLT y[5] = {y1,y1,y2,y2,y1};
    plline(5,x,y);
}

void line(PLFLT x1, PLFLT y1, PLFLT x2, PLFLT y2)
{
    PLFLT x[2]={x1,x2};
    PLFLT y[2]={y1,y2};
    plline(2,x,y);
}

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

void text(PLFLT x, PLFLT y, const char *t)
{
    plptex(x,y,1,0,0.5,t);
}

void arrowRight(PLFLT x, PLFLT y)
{
    /* line */
    line(x, y, x+6, y);

    /* triangle head */
    drawTriangle(x+6, y,
                 x+3, y+2,
                 x+3, y-2);
}

void arrowLeft(PLFLT x, PLFLT y)
{
    line(x, y, x-6, y);

    drawTriangle(x-6, y,
                 x-3, y+2,
                 x-3, y-2);
}

void arrowUp(PLFLT x, PLFLT y)
{
    line(x, y, x, y+6);

    drawTriangle(x, y+6,
                 x-2, y+3,
                 x+2, y+3);
}

void arrowDown(PLFLT x, PLFLT y)
{
    line(x, y, x, y-6);

    drawTriangle(x, y-6,
                 x-2, y-3,
                 x+2, y-3);
}

int main(void)
{
    plinit();
    
    /* WIDER canvas */
    plenv(0,280,0,120,0,0);

    plcol0(1);
    plwidth(1);
    plschr(0,0.75);

    /* ================= LEFT SIDE ================= */
	
    rect(20,95,20,90);
    text(60,93,"CONTAINMENT");
    text(60,86,"STRUCTURE");

	
    ellipse(50,50,16,18);
    text(50,45,"Reactor");
	
    line(46,68,46,56);
    line(50,70,50,56);
    line(54,68,54,56);
    text(50,72,"Control Rods");

    rect(70,90,45,70);
    text(80,62,"Steam");
    text(80,57,"Generator");

    ellipse(70,28,4,4);
    text(70,35,"Pump");

    /* internal loop */
    plwidth(3);
    line(30,28,85,28);
    line(30,28,30,40);
    line(30,40,40,40);
    line(85,28,85,52);

    line(62,52,85,52);

    /* steam line */
    line(85,65,85,80);
    line(85,80,155,80);
    plwidth(1);
    text(120,85,"Steam Line");
    
    //Arrows
    arrowDown(82, 42);
    arrowLeft(50,25);

    /* ================= MIDDLE ================= */

    ellipse(120,54,4,4);
    text(125,62,"Pump");

    rect(140,165,45,65);
    text(152,48,"Turbine");
    for(int i=0;i<5;i++)
        line(160,62-i*2,145,60-i*2);

    rect(170,200,50,70);
    text(185,60,"Generator");

    line(165,55,170,55);

    text(185,115,"Switchyard");
    line(185,70,185,80);
    drawTriangle(160, 90, 170, 90, 165, 110);
    drawTriangle(170, 85, 180, 85, 175, 105);
    drawTriangle(180, 80, 190, 80, 185, 100);
    line(145,110,165,110);
    line(165,110,175,105);
    line(175,105,185,100);

    rect(135,175,25,45);
    text(155,35,"Condenser");

    line(150,45,150,45);

    line(150,15,150,27);
    text(150,8,"Water");

    /* return loop */
    plwidth(3);
    line(137,27,120,27);
    line(120,27,120,53);
    line(88,53,120,53);
    line(155,80,155,65);
    
    //arrows
    plwidth(1);
    arrowLeft(128, 24);
    arrowLeft(105, 50);
    arrowRight(120, 76);

    /* ================= RIGHT SIDE ================= */

    rect(215,230,65,90);
    rect(235,250,58,83);
    text(240,98,"Cooling");
    text(240,92,"Towers");

    ellipse(260,45,12,5);
    text(260,45,"Reservoir");
	
	//whole big system of tubes and stuff
	plwidth(3);
    line(165,30,165,40);
    line(165,30,255,30);
    line(165,40,230,40);
    line(230,40,230,62);
    line(255,30,255,41);
    line(215,60,215,60);
    line(230,50,255,50);
    line(250,62,260,62);
    line(260,62,260,50);
    line(238,58,238,30);

    line(230,62,235,62);
    
	plwidth(1);
    text(215,25,"Cooling Water");
    
    //arrows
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
