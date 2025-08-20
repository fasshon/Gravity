#include <iostream>
#include <GLFW/glfw3.h>
#include <cmath>
#include <chrono>
#include <thread>
#include <Windows.h>
#include <vector>
#include <cstdlib>


#define M_PI 3.141

GLFWwindow* StartGLFW();




struct Vector2
{
    float x;
    float y;
};


struct Circle
{
    //Circle Tings
    //Circle Tings
    float Segments = 100;
    float Radius;
    //Circle Tings
    //Circle Tings
    std::string MassName;
    float Xpos;
    float Ypos;
    float mass;
    Vector2 Velocity;
};

Circle Sun;
Circle Earth;

std::vector<Circle> CircleList;

Vector2 ScreenSize(1400, 1000);
Vector2 Center(ScreenSize.x/2, ScreenSize.y/2);

float firstX = Center.x;
float FirstY = Center.y;




float FindDistance(float Fx, float Fy, float Sx, float Sy);
bool LoadCircles();
void DrawCircle(float x, float y, float radius, int segments);

float CurrentX = firstX;
float CurrentY = FirstY;

void SimulateGravity()
{
    float G = 0.010f;

    for (int i = 0; i < CircleList.size(); i++)
    {
        Circle& CurrentCircle = CircleList[i]; // use reference!

        for (int j = 0; j < CircleList.size(); j++)
        {
            if (i == j) continue;

            Circle& OtherCircle = CircleList[j];
            float dx = OtherCircle.Xpos - CurrentCircle.Xpos;
            float dy = OtherCircle.Ypos - CurrentCircle.Ypos;
            float distance = sqrt(dx * dx + dy * dy);
            if (distance < 1.0f) distance = 1.0f;

            float force = G * CurrentCircle.mass * OtherCircle.mass / (distance * distance);

            float ax = force * dx / distance / CurrentCircle.mass;
            float ay = force * dy / distance / CurrentCircle.mass;

            CurrentCircle.Velocity.x += ax;
            CurrentCircle.Velocity.y += ay;
        }

        CurrentCircle.Xpos += CurrentCircle.Velocity.x;
        CurrentCircle.Ypos += CurrentCircle.Velocity.y;

        if (CurrentCircle.Xpos + CurrentCircle.Radius > 1400) {
            CurrentCircle.Xpos = 1400 - CurrentCircle.Radius; // move back inside
            CurrentCircle.Velocity.x *= -1; // reverse X velocity
        }
        if (CurrentCircle.Xpos - CurrentCircle.Radius < 0) {
            CurrentCircle.Xpos = CurrentCircle.Radius;
            CurrentCircle.Velocity.x *= -1;
        }

        // Check Y boundaries
        if (CurrentCircle.Ypos + CurrentCircle.Radius > 1000) {
            CurrentCircle.Ypos = 1000 - CurrentCircle.Radius;
            CurrentCircle.Velocity.y *= -1; // reverse Y velocity
        }
        if (CurrentCircle.Ypos - CurrentCircle.Radius < 0) {
            CurrentCircle.Ypos = CurrentCircle.Radius;
            CurrentCircle.Velocity.y *= -1;
        }

        // Draw circle
        if (CurrentCircle.MassName == "Sun")
        {
            glColor3f(1.0f, 1.0f, 1.0f);
            DrawCircle(CurrentCircle.Xpos, CurrentCircle.Ypos, CurrentCircle.Radius, CurrentCircle.Segments);
        }
        else
        {
            glColor3f(0.0f, 0.0f, 1.0f);
            DrawCircle(CurrentCircle.Xpos, CurrentCircle.Ypos, CurrentCircle.Radius, CurrentCircle.Segments);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}



// Function to draw a circle
void DrawCircle(float x, float y, float radius, int segments) {

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y); // center of circle
    for (int i = 0; i <= segments; i++) {
        float angle = i * 2.0f * M_PI / segments;
        float dx = radius * cos(angle);
        float dy = radius * sin(angle);
        glVertex2f(x + dx, y + dy);
    }

    glEnd();
}


int main() {

    GLFWwindow* window = StartGLFW();
    if (!window) return -1;
    // Set up 2D orthographic projection
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, 1400, 0, 1000, -1, 1); // left, right, bottom, top, near, far
    glMatrixMode(GL_MODELVIEW);


    LoadCircles();

    while (!glfwWindowShouldClose(window)) {
        glClear(GL_COLOR_BUFFER_BIT);

        SimulateGravity();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

GLFWwindow* StartGLFW() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW, panic!" << std::endl;
        return nullptr;
    }

    GLFWwindow* window = glfwCreateWindow(ScreenSize.x, ScreenSize.y, "gravity_sim", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window!" << std::endl;
        glfwTerminate();
        return nullptr;
    }

    glfwMakeContextCurrent(window);
    return window;
}


bool LoadCircles() {
    Sun.MassName = "Sun";
    Sun.mass = 1988400;
    Sun.Xpos = 1200;
    Sun.Ypos = 950;
    Sun.Velocity = { 0, 0 };
    Sun.Radius = 50;

    Earth.MassName = "Earth";
    Earth.mass = 1988400;
    Earth.Xpos = 100;
    Earth.Ypos = 50;
    Earth.Velocity = { 0, 2 };
    Earth.Radius = 50;

    CircleList.push_back(Sun);
    CircleList.push_back(Earth);

    return true;
}


float FindDistance(float Fx, float Fy, float Sx, float Sy)
{
    float XD = Fx - Sx;
    float YD = Fy - Sy;

    return sqrt(XD * XD + YD * YD);
}
