#include <GL/glut.h>
#include <cmath>
#include <string>

int startTime;

// ---------- BASIC DRAWING FUNCTIONS ----------

void rect(float x1,float y1,float x2,float y2,
          float r,float g,float b) {
    glColor3f(r,g,b);
    glBegin(GL_QUADS);
    glVertex2f(x1,y1);
    glVertex2f(x2,y1);
    glVertex2f(x2,y2);
    glVertex2f(x1,y2);
    glEnd();
}

void circle(float x,float y,float radius,
            float r,float g,float b) {
    glColor3f(r,g,b);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x,y);
    for(int i=0;i<=60;i++) {
        float a=2*3.14159f*i/60;
        glVertex2f(x+cos(a)*radius,y+sin(a)*radius);
    }
    glEnd();
}

void line(float x1,float y1,float x2,float y2,
          float r,float g,float b,float width=2) {
    glColor3f(r,g,b);
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex2f(x1,y1);
    glVertex2f(x2,y2);
    glEnd();
}

void text(float x,float y,const char* str,float r,float g,float b) {
    glColor3f(r,g,b);
    glRasterPos2f(x,y);
    for(int i=0;str[i]!='\0';i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,str[i]);
}

void polygon(float x1,float y1,float x2,float y2,
             float x3,float y3,float r,float g,float b) {
    glColor3f(r,g,b);
    glBegin(GL_TRIANGLES);
    glVertex2f(x1,y1);
    glVertex2f(x2,y2);
    glVertex2f(x3,y3);
    glEnd();
}

// ---------- SKY AND NATURE ----------

void cloud(float x,float y,float s) {
    circle(x,y,s,0.95,0.96,1.0);
    circle(x+25*s,y+12*s,s*0.8,0.95,0.96,1.0);
    circle(x+50*s,y,s*0.9,0.95,0.96,1.0);
    circle(x+25*s,y-10*s,s*0.8,0.95,0.96,1.0);
}

void sun() {
    circle(680,510,42,1.0,0.82,0.15);
    for(int i=0;i<8;i++) {
        float a=i*3.14159f/4;
        line(680+50*cos(a),510+50*sin(a),
             680+65*cos(a),510+65*sin(a),1.0,0.75,0.1,3);
    }
}

void drawBird(float x,float y) {
    line(x-9,y,x,y+7,0.05,0.05,0.05,2);
    line(x,y+7,x+9,y,0.05,0.05,0.05,2);
}

void birds(float t) {
    float x=fmod(t*30,900);
    drawBird(x,455);
    drawBird(x+35,470);
    drawBird(x+70,450);
}

// ---------- VILLAGE ----------

void tree(float x,float y) {
    rect(x-8,y,x+8,y+65,0.40,0.22,0.08);
    circle(x,y+85,30,0.10,0.48,0.18);
    circle(x-20,y+70,22,0.12,0.55,0.20);
    circle(x+20,y+70,22,0.12,0.55,0.20);
}

void house(float x,float y) {
    rect(x,y,x+120,y+95,0.92,0.66,0.38);
    polygon(x-15,y+95,x+60,y+155,x+135,y+95,0.60,0.18,0.12);
    rect(x+48,y,x+75,y+65,0.35,0.16,0.08);
    rect(x+10,y+45,x+35,y+75,0.45,0.80,0.95);
    rect(x+85,y+45,x+110,y+75,0.45,0.80,0.95);
}

void flower(float x,float y) {
    line(x,y-15,x,y+10,0.05,0.45,0.08,2);
    circle(x,y+12,5,1.0,0.25,0.55);
    circle(x-7,y+12,5,1.0,0.75,0.1);
    circle(x+7,y+12,5,1.0,0.75,0.1);
}

void farmer(float x,float y) {
    circle(x,y+48,11,0.85,0.58,0.35);
    rect(x-10,y+20,x+10,y+43,0.15,0.35,0.85);
    line(x-5,y+20,x-12,y,0.15,0.15,0.15,4);
    line(x+5,y+20,x+12,y,0.15,0.15,0.15,4);
    line(x-10,y+35,x-25,y+22,0.85,0.58,0.35,3);
    line(x+10,y+35,x+22,y+22,0.85,0.58,0.35,3);
}

void boat(float x) {
    glColor3f(0.40,0.12,0.05);
    glBegin(GL_POLYGON);
    glVertex2f(x,150); glVertex2f(x+130,150);
    glVertex2f(x+110,112); glVertex2f(x+20,112);
    glEnd();
    rect(x+60,150,x+80,205,0.90,0.35,0.12);
    polygon(x+80,155,x+80,200,x+115,155,0.95,0.90,0.65);
}

void river() {
    rect(0,0,800,205,0.10,0.45,0.75);
    for(int i=0;i<10;i++) {
        float x=i*90+20;
        line(x,70,x+45,70,0.55,0.80,0.95,2);
        line(x+30,115,x+70,115,0.55,0.80,0.95,2);
    }
}

void villageScene(float t) {
    rect(0,205,800,600,0.42,0.78,0.98);
    sun(); cloud(100,500,0.7); cloud(400,530,0.8); cloud(700,470,0.7);
    birds(t);
    polygon(0,205,180,390,360,205,0.25,0.55,0.28);
    polygon(250,205,500,370,750,205,0.20,0.50,0.25);
    rect(0,205,800,250,0.25,0.60,0.22);
    house(60,250); house(350,250);
    tree(280,245); tree(550,245); tree(740,245);
    farmer(520,260); farmer(610,260);
    river();
    boat(fmod(t*35,950)-120);
    for(int i=0;i<12;i++) flower(20+i*65,220);
    text(25,565,"VILLAGE MORNING",0.10,0.25,0.15);
}

// ---------- SCHOOL SCENE ----------

void school() {
    rect(0,0,800,600,0.48,0.80,0.98);
    cloud(100,500,0.7); cloud(600,520,0.8); sun();
    rect(0,0,800,220,0.25,0.60,0.25);
    rect(220,230,600,420,0.95,0.75,0.35);
    polygon(190,420,410,510,630,420,0.65,0.15,0.12);
    rect(370,230,440,345,0.35,0.20,0.12);
    for(int i=0;i<4;i++)
        rect(245+i*85,330,285+i*85,375,0.35,0.75,0.95);
    rect(320,430,500,465,0.95,0.95,0.80);
    text(340,442,"MY SCHOOL",0.15,0.15,0.50);
    circle(410,490,12,0.95,0.75,0.10);
    line(410,502,410,520,0.15,0.15,0.15,3);
    tree(100,220); tree(700,220);
    text(25,565,"SCHOOL TIME",0.10,0.20,0.50);
}

void student(float x,float y,float step,int color) {
    circle(x,y+55,11,0.85,0.58,0.38);
    circle(x,y+64,10,0.12,0.07,0.04);
    if(color==0) rect(x-11,y+25,x+11,y+45,0.95,0.95,0.90);
    else rect(x-11,y+25,x+11,y+45,0.20,0.40,0.90);
    rect(x-17,y+28,x-11,y+45,0.85,0.15,0.12);
    line(x-5,y+25,x-9+step,y,0.10,0.10,0.10,4);
    line(x+5,y+25,x+9-step,y,0.10,0.10,0.10,4);
    line(x-10,y+40,x-18-step,y+27,0.85,0.58,0.38,3);
    line(x+10,y+40,x+18+step,y+27,0.85,0.58,0.38,3);
}

void schoolStudents(float t) {
    float x1=50+t*32, x2=0+t*32;
    float step=sin(t*9)*7;
    student(x1,215,step,0);
    student(x2,215,-step,1);
    student(x2-100,215,step,0);
}

// ---------- MODERN SCHOOL CAMPUS ----------

void modernStudent(float x,float y,float step,int type) {
    circle(x,y+54,10,0.82,0.58,0.40);
    circle(x,y+62,9,0.12,0.07,0.04);
    if(type==0) {
        rect(x-10,y+25,x+10,y+44,0.92,0.92,0.88);
        rect(x-10,y+25,x+10,y+30,0.12,0.25,0.65);
    } else rect(x-10,y+25,x+10,y+44,0.18,0.30,0.68);
    rect(x-16,y+29,x-10,y+43,0.78,0.12,0.12);
    line(x-4,y+25,x-9+step,y,0.12,0.12,0.12,4);
    line(x+4,y+25,x+9-step,y,0.12,0.12,0.12,4);
    line(x-9,y+39,x-17-step,y+25,0.82,0.58,0.40,3);
    line(x+9,y+39,x+17+step,y+25,0.82,0.58,0.40,3);
}

void modernSchoolBus(float x) {
    rect(x,48,x+145,105,0.95,0.68,0.10);
    rect(x+8,78,x+32,98,0.55,0.82,0.96);
    rect(x+38,78,x+62,98,0.55,0.82,0.96);
    rect(x+68,78,x+92,98,0.55,0.82,0.96);
    rect(x+98,78,x+122,98,0.55,0.82,0.96);
    rect(x+125,55,x+140,75,0.85,0.18,0.12);
    circle(x+30,48,11,0.05,0.05,0.05); circle(x+115,48,11,0.05,0.05,0.05);
    circle(x+30,48,5,0.65,0.65,0.65); circle(x+115,48,5,0.65,0.65,0.65);
}

void modernSchoolScene(float t) {
    rect(0,0,800,600,0.55,0.82,0.98);
    circle(700,510,35,1.0,0.84,0.18);
    cloud(110,510,0.65); cloud(560,535,0.70);
    rect(0,0,800,185,0.25,0.58,0.28);
    rect(170,205,650,475,0.88,0.88,0.82);
    rect(170,430,650,475,0.18,0.34,0.58);
    rect(190,215,630,430,0.78,0.84,0.88);
    line(190,320,630,320,0.35,0.42,0.48,3);
    line(190,375,630,375,0.35,0.42,0.48,3);
    for(int row=0;row<3;row++) for(int col=0;col<7;col++) {
        float wx=210+col*58, wy=340-row*58;
        rect(wx,wy,wx+34,wy+27,0.20,0.58,0.78);
        line(wx+17,wy,wx+17,wy+27,0.82,0.88,0.90,2);
    }
    rect(365,205,455,305,0.32,0.20,0.13);
    rect(380,205,440,285,0.35,0.68,0.82);
    rect(290,445,530,470,0.96,0.91,0.72);
    text(325,453,"MODERN SCHOOL",0.08,0.16,0.35);
    rect(30,170,770,182,0.65,0.68,0.70);
    rect(65,170,75,250,0.18,0.22,0.28);
    rect(725,170,735,250,0.18,0.22,0.28);
    for(int i=0;i<7;i++) line(85+i*18,175,85+i*18,245,0.20,0.25,0.30,3);
    tree(105,180); tree(690,180);
    circle(260,190,12,0.95,0.35,0.20); circle(280,190,12,1.0,0.78,0.12);
    circle(540,190,12,0.95,0.35,0.20); circle(560,190,12,1.0,0.78,0.12);
    float walk=fmod(t*48,760), step=sin(t*10)*6;
    modernStudent(100+walk,185,step,0);
    modernStudent(210+fmod(t*38,650),185,-step,1);
    modernStudent(480+fmod(t*30,300),185,step,0);
    modernStudent(575,185,step,1); modernStudent(615,185,-step,0);
    rect(0,0,800,42,0.20,0.20,0.22);
    modernSchoolBus(fmod(t*65,980)-150);
    text(25,565,"MODERN SCHOOL CAMPUS",0.08,0.18,0.35);
}

// ---------- RAIN AND STORM ----------

void rain(float t) {
    glColor3f(0.65,0.78,0.95); glLineWidth(2);
    for(int i=0;i<110;i++) {
        float x=fmod(i*79+t*160,850), y=fmod(i*43+t*250,600);
        glBegin(GL_LINES); glVertex2f(x,y); glVertex2f(x-8,y-20); glEnd();
    }
}

void lightning(float t) {
    if(fmod(t*2,2)<0.22) {
        glColor3f(1.0,1.0,0.70); glLineWidth(5);
        glBegin(GL_LINE_STRIP);
        glVertex2f(550,530); glVertex2f(520,460);
        glVertex2f(545,460); glVertex2f(490,360);
        glEnd();
    }
}

void umbrella(float x,float y) {
    glColor3f(0.85,0.15,0.20);
    glBegin(GL_TRIANGLE_FAN); glVertex2f(x,y);
    for(int i=0;i<=20;i++) {
        float a=3.14159f*i/20;
        glVertex2f(x+25*cos(a),y+15*sin(a));
    }
    glEnd();
    line(x,y,x,y-25,0.10,0.10,0.10,2);
}

void rainyScene(float t) {
    rect(0,0,800,600,0.10,0.14,0.28);
    cloud(120,500,0.9); cloud(400,530,1.0); cloud(700,500,0.9);
    rect(0,0,800,220,0.12,0.32,0.24);
    house(60,220); house(600,220); tree(400,220);
    float x=650-fmod(t*35,750);
    student(x,225,sin(t*8)*5,0); umbrella(x,300);
    rain(t); lightning(t);
    rect(0,0,800,100,0.10,0.40,0.65);
    boat(fmod(t*30,950)-120);
    text(25,565,"RAINY AFTERNOON",0.95,0.95,0.85);
}

// ---------- CITY SCENE ----------

void building(float x,float w,float h,float r,float g,float b) {
    rect(x,150,x+w,150+h,r,g,b);
    for(int i=0;i<3;i++) for(int j=0;j<5;j++)
        rect(x+12+i*32,170+j*45,x+28+i*32,195+j*45,0.95,0.82,0.35);
}

void car(float x,float y,float r,float g,float b) {
    rect(x,y,x+100,y+35,r,g,b);
    polygon(x+18,y+35,x+40,y+62,x+78,y+35,r,g,b);
    rect(x+42,y+40,x+68,y+55,0.55,0.82,0.95);
    circle(x+22,y,12,0.05,0.05,0.05); circle(x+78,y,12,0.05,0.05,0.05);
    circle(x+22,y,5,0.65,0.65,0.65); circle(x+78,y,5,0.65,0.65,0.65);
}

void bus(float x) {
    rect(x,75,x+145,135,0.90,0.65,0.10);
    rect(x+12,105,x+35,125,0.55,0.82,0.95);
    rect(x+45,105,x+68,125,0.55,0.82,0.95);
    rect(x+78,105,x+101,125,0.55,0.82,0.95);
    rect(x+111,105,x+134,125,0.55,0.82,0.95);
    circle(x+30,75,12,0.05,0.05,0.05); circle(x+115,75,12,0.05,0.05,0.05);
}

void rickshaw(float x) {
    rect(x,70,x+75,95,0.15,0.65,0.25);
    polygon(x+5,95,x+25,130,x+60,95,0.95,0.20,0.20);
    circle(x+15,65,10,0.05,0.05,0.05); circle(x+65,65,10,0.05,0.05,0.05);
    line(x+25,95,x+15,115,0.10,0.10,0.10,2);
}

void trafficLight(bool green) {
    rect(730,160,740,350,0.20,0.20,0.20);
    rect(710,330,760,450,0.10,0.10,0.10);
    circle(735,425,13,green?0.30:0.95,green?0.10:0.05,0.05);
    circle(735,390,13,1.0,0.75,0.05);
    circle(735,355,13,0.05,green?0.9:0.2,0.1);
}

void pedestrian(float x,float y,float step,int shirt) {
    circle(x,y+35,7,0.82,0.60,0.43);
    if(shirt==0) rect(x-7,y+17,x+7,y+30,0.15,0.38,0.78);
    else if(shirt==1) rect(x-7,y+17,x+7,y+30,0.82,0.18,0.20);
    else rect(x-7,y+17,x+7,y+30,0.12,0.55,0.32);
    line(x-3,y+17,x-6+step,y,0.12,0.12,0.12,3);
    line(x+3,y+17,x+6-step,y,0.12,0.12,0.12,3);
    line(x-6,y+27,x-12-step,y+17,0.82,0.60,0.43,2);
    line(x+6,y+27,x+12+step,y+17,0.82,0.60,0.43,2);
}

void cng(float x,float y) {
    rect(x,y,x+72,y+30,0.12,0.62,0.35);
    polygon(x+8,y+30,x+25,y+48,x+58,y+30,0.12,0.62,0.35);
    rect(x+25,y+33,x+51,y+45,0.55,0.82,0.92);
    circle(x+15,y,9,0.05,0.05,0.05); circle(x+59,y,9,0.05,0.05,0.05);
}

void motorcycle(float x,float y) {
    circle(x+12,y,9,0.04,0.04,0.04); circle(x+58,y,9,0.04,0.04,0.04);
    line(x+12,y,x+30,y+18,0.85,0.15,0.12,4);
    line(x+30,y+18,x+58,y,0.85,0.15,0.12,4);
    line(x+30,y+18,x+42,y+20,0.10,0.10,0.10,3);
    circle(x+36,y+34,7,0.82,0.60,0.43);
    line(x+36,y+27,x+30,y+17,0.12,0.25,0.65,5);
}

void streetShop(float x,float y,const char* name) {
    rect(x,y,x+105,y+65,0.82,0.72,0.52);
    rect(x-4,y+62,x+109,y+82,0.72,0.12,0.15);
    rect(x+8,y+25,x+97,y+55,0.30,0.62,0.78);
    text(x+12,y+68,name,1.0,1.0,0.85);
}

void flyover(float t,bool night) {
    rect(0,270,800,292,0.38,0.40,0.43);
    rect(0,292,800,300,0.72,0.74,0.76);
    rect(90,170,108,270,0.48,0.49,0.51);
    rect(380,170,398,270,0.48,0.49,0.51);
    rect(680,170,698,270,0.48,0.49,0.51);
    float fx=fmod(t*45,980)-130;
    rect(fx,300,fx+70,325,0.82,0.18,0.16);
    rect(fx+12,312,fx+55,323,0.55,0.80,0.92);
    circle(fx+15,300,7,0.05,0.05,0.05); circle(fx+57,300,7,0.05,0.05,0.05);
    float bx=800-fmod(t*34,980);
    rect(bx,300,bx+85,330,0.90,0.65,0.12);
    rect(bx+10,310,bx+72,325,0.55,0.82,0.94);
    circle(bx+18,300,7,0.05,0.05,0.05); circle(bx+68,300,7,0.05,0.05,0.05);
}

void cityScene(float t) {
    bool night=(t>8.0f);
    if(!night) rect(0,150,800,600,0.35,0.68,0.88);
    else rect(0,150,800,600,0.06,0.09,0.20);
    if(!night) {
        circle(700,520,34,1.0,0.82,0.18);
        cloud(100,520,0.55); cloud(500,545,0.60);
    } else {
        circle(700,520,25,0.88,0.90,1.0);
        for(int i=0;i<25;i++) circle((i*83)%790+5,(i*47)%170+390,2,1.0,1.0,0.85);
    }
    building(0,105,300,0.30,0.36,0.48);
    building(105,105,390,0.40,0.30,0.52);
    building(210,95,320,0.24,0.43,0.52);
    building(305,115,420,0.34,0.32,0.52);
    building(420,100,350,0.25,0.42,0.48);
    building(520,115,405,0.42,0.30,0.40);
    building(635,165,330,0.28,0.38,0.52);
    if(night) for(int b=0;b<7;b++) {
        float bx=b*112;
        for(int row=0;row<5;row++) for(int col=0;col<2;col++)
            rect(bx+18+col*35,185+row*43,bx+30+col*35,202+row*43,1.0,0.78,0.30);
    }
    streetShop(18,185,"CAFE"); streetShop(140,185,"MART"); streetShop(555,185,"SHOP");
    flyover(t,night);
    rect(0,150,800,178,0.62,0.61,0.56);
    rect(0,0,800,150,0.16,0.17,0.19);
    rect(0,143,800,150,0.95,0.82,0.25);
    for(int i=0;i<8;i++) rect(i*120,68,i*120+62,73,0.95,0.92,0.78);
    float c1=fmod(t*85,1000)-120, c2=800-fmod(t*72,1000), c3=fmod(t*60+300,1000)-120;
    car(c1,92,0.15,0.55,0.88); car(c2,35,0.90,0.65,0.12); car(c3,92,0.82,0.18,0.25);
    float busX=800-fmod(t*48,1050);
    bus(busX); cng(fmod(t*67+180,950)-90,30);
    motorcycle(800-fmod(t*95+250,950),92);
    rickshaw(fmod(t*42+450,900)-80);
    float p=fmod(t*24,850)-25, s=sin(t*9)*4;
    pedestrian(p,180,s,0); pedestrian(p+95,180,-s,1);
    pedestrian(p+210,180,s,2);
    pedestrian(790-fmod(t*28,850),180,-s,1);
    pedestrian(650-fmod(t*20+100,850),180,s,0);
    trafficLight(fmod(t,8.0f)>4.0f);
    if(night) text(25,565,"DHAKA CITY - EVENING",1.0,0.88,0.45);
    else text(25,565,"MODERN CROWDED CITY",0.08,0.18,0.30);
}

// ---------- ENDING TITLE ----------

void ending(float t) {
    rect(0,0,800,600,0.05,0.08,0.20);
    circle(400,380,75,0.95,0.70,0.20);
    text(225,280,"A DAY IN BANGLADESH",1.0,0.90,0.55);
    text(245,235,"FROM VILLAGE TO CITY",0.75,0.90,1.0);
    text(285,170,"Thank You!",0.95,0.95,0.95);
}

// ---------- DISPLAY ----------

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    float t=(glutGet(GLUT_ELAPSED_TIME)-startTime)/1000.0f;
    t=fmod(t,45.0f);
    if(t<5) villageScene(t);
    else if(t<11) { school(); schoolStudents(t-5); }
    else if(t<17) rainyScene(t-11);
    else if(t<26) modernSchoolScene(t-17);
    else if(t<41) cityScene(t-26);
    else ending(t-41);
    glutSwapBuffers();
}

// ---------- TIMER ----------

void update(int value) {
    glutPostRedisplay();
    glutTimerFunc(16,update,0);
}

// ---------- MAIN ----------

void init() {
    glClearColor(0.5,0.7,1.0,1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,800,0,600);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc,char** argv) {
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800,600);
    glutInitWindowPosition(100,50);
    glutCreateWindow("A Day in Bangladesh");
    init();
    startTime=glutGet(GLUT_ELAPSED_TIME);
    glutDisplayFunc(display);
    glutTimerFunc(16,update,0);
    glutMainLoop();
    return 0;
}
