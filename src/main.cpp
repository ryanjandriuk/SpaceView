#include "Math/CommonMath.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <chrono>
#include <iostream>

using namespace Winston::Math;

void DrawPixel(int x_pos, int y_pos, Vector3 color) 
{
    glColor3f(color.x(), color.y(), color.z());
    glVertex2i(x_pos, y_pos);
}

unsigned long long GetTime()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

inline float Sphere(Vector3 pos, Vector3 orig, float r, NormedSpace<Vector3, float>& ms)
{
    return ms.Subtract(ms.Metric(pos, orig), r);
}

float spherer = 1;

Vector3 sphere1_pos(4, 2, -1);
Vector3 sphere2_pos(4, 3, 1);
Vector3 sphere3_pos(4, -3, 2);
Vector3 sphere4_pos(3, 0, 0);
Vector3 sphere5_pos(4.4, 0, 1.5);
float GetDist(Vector3& point, NormedSpace<Vector3, float>& ips)
{
    float s1 = Sphere(point, sphere1_pos, 1, ips);
    float s2 = Sphere(point, sphere2_pos, 0.9, ips);
    float s3 = Sphere(point, sphere3_pos, 1.1, ips);
    float s4 = Sphere(point, sphere4_pos, 0.8, ips);
    float s5 = Sphere(point, sphere5_pos, 0.65, ips);

    float min = std::min({ s1, s2, s3, s4, s5 });

    return min;
}


Vector3 RayMarch(Vector3 origin, Vector3 direction, NormedSpace<Vector3, float>& ips)
{

    float total_dist = 0;
    int i = 0;
    Vector3 current_point = origin;
    
    for (; i < 200; i++)
    {
        current_point = ips.Add(origin, ips.Scale(total_dist, direction));
        float ds = GetDist(current_point, ips);

        if (ds < 0.00001f) break;

        // total_dist += ds * (ds/d(p0, p0 + ds * dir))
        // do this to correct for dir not being a normalized vector
        total_dist = ips.Add(total_dist, ds);
        
        if (total_dist > 100.f) break;

    }

    current_point = ips.Add(origin, ips.Scale(total_dist, direction));
    float end_dist = ips.Metric(origin, current_point);
    if (end_dist > 100.f)
    {
        return Vector3(1, 1, 1);
    }

    //return Vector3((float)i / 100.0f, (float)i / 100.0f, (float)i / 100.0f);
    return Vector3((float)end_dist * end_dist /100.0f, (float)end_dist * end_dist / 100.0f, (float)end_dist * end_dist / 100.0f);
}

void OnWindowResize(GLFWwindow*, int width, int height)
{
    glViewport(0, 0, width, height);
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    int window_width = 640;
    int window_height = 480;
    GLFWwindow* window = glfwCreateWindow(window_width, window_height, "SpaceView", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Could not create window\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);
    glfwSetFramebufferSizeCallback(window, OnWindowResize);

    NormedSpace<Vector3, float>& ips = EuclideanNormR3;

    float aspect_ratio = ips.Divide((float)window_width, window_height);
    int image_width = window_width;
    int image_height = window_height;

    float focal_length = 1.f;
    float viewport_height = 2.f;
    float viewport_width = ips.Multiply(viewport_height, aspect_ratio);
    Vector3 cam_pos(0, 0, 0);

    Vector3 viewport_u(0, viewport_width, 0);
    Vector3 viewport_v(0, 0, ips.Negate(viewport_height));

    Vector3 pixel_delta_u = ips.Divide(viewport_u, image_width);
    Vector3 pixel_delta_v = ips.Divide(viewport_v, image_height);

    Vector3 viewport_upper_left = ips.Subtract(ips.Subtract(ips.Add(
        cam_pos, Vector3(focal_length, 0, 0)),
        ips.Divide(viewport_u, 2)),
        ips.Divide(viewport_v, 2));

    Vector3 pixel00_loc = ips.Add(viewport_upper_left, ips.Multiply(0.5f, ips.Add(pixel_delta_u, pixel_delta_v)));

    unsigned long long endOfMeasure = GetTime();
    unsigned long long startOfMeasure = GetTime();
    unsigned long long endOfFrame = GetTime();
    unsigned long long startOfFrame = GetTime();
    unsigned int framenum = 0;
    double deltaTime;
    while (!glfwWindowShouldClose(window))
    {
        glfwGetWindowSize(window, &window_width, &window_height);
        startOfFrame = GetTime();
        deltaTime = (startOfFrame - endOfFrame) / 1000.0;
        endOfFrame = startOfFrame;
        framenum++;
        if (framenum % 10 == 0)
        {
            endOfMeasure = GetTime();
            float time_per_frame = (endOfMeasure - startOfMeasure) / 1000.0 / framenum;
            std::cout << "FPS: " << 1 / time_per_frame << '\n';

            framenum = 0;
            startOfMeasure = GetTime();
        }

        int W_KEY_STATE = glfwGetKey(window, GLFW_KEY_W);
        int A_KEY_STATE = glfwGetKey(window, GLFW_KEY_A);
        int S_KEY_STATE = glfwGetKey(window, GLFW_KEY_S);
        int D_KEY_STATE = glfwGetKey(window, GLFW_KEY_D);
        int E_KEY_STATE = glfwGetKey(window, GLFW_KEY_E);
        int Q_KEY_STATE = glfwGetKey(window, GLFW_KEY_Q);
        int SPACE_KEY_STATE = glfwGetKey(window, GLFW_KEY_SPACE);
        int CTRL_KEY_STATE = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL);
        int UP_KEY_STATE = glfwGetKey(window, GLFW_KEY_UP);
        int DOWN_KEY_STATE = glfwGetKey(window, GLFW_KEY_DOWN);
        int LEFT_KEY_STATE = glfwGetKey(window, GLFW_KEY_LEFT);
        int RIGHT_KEY_STATE = glfwGetKey(window, GLFW_KEY_RIGHT);

        cam_pos.x() += (W_KEY_STATE - S_KEY_STATE) * deltaTime;
        cam_pos.y() += (D_KEY_STATE - A_KEY_STATE) * deltaTime;
        cam_pos.z() += (SPACE_KEY_STATE - CTRL_KEY_STATE) * deltaTime;
        focal_length += (UP_KEY_STATE - DOWN_KEY_STATE) * deltaTime;

        glClear(GL_COLOR_BUFFER_BIT);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0.0f, window_width, window_height, 0.0f, 0.0f, 1.0f);
        glMatrixMode(GL_MODELVIEW);
        glBegin(GL_POINTS);

        viewport_upper_left = ips.Subtract(ips.Subtract(ips.Add(
            cam_pos, Vector3(focal_length, 0, 0)),
            ips.Divide(viewport_u, 2)),
            ips.Divide(viewport_v, 2));

        pixel00_loc = ips.Add(viewport_upper_left, ips.Multiply(0.5f, ips.Add(pixel_delta_u, pixel_delta_v)));

        for (int x = 0; x < window_width; x++)
        {
            for (int y = 0; y < window_height; y++)
            {
                /*Vector2 fragcoord(x, y);
                Vector2 uv = (fragcoord * 2.f - iResolution) / iResolution.y;

                Vector3 ray_dir = ips.Normalize(Vector3(spherer, -uv.x, -uv.y));*/

                Vector3 pixel_center = pixel00_loc + (x * pixel_delta_u) + (y * pixel_delta_v);
                Vector3 ray_direction = ips.Normalize(pixel_center - cam_pos);

                Vector3 color = RayMarch(cam_pos, ray_direction, ips);
                DrawPixel(x, y, color);
            }
        }

        glEnd();
        glfwSwapBuffers(window);
        glfwPollEvents();

    }

    glfwDestroyWindow(window);
    glfwTerminate();
}
