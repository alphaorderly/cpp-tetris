#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fmt/core.h>

int main()
{
    // GLFW 초기화하기
    /**
     * GLFW는 OpenGL 컨텍스트와 윈도우를 생성하고 관리하는 라이브러리입니다.
     * OpenGL은 그래픽 렌더링을 위한 API로, GLFW는 이를 쉽게 사용할 수 있도록 도와줍니다.
     * GLFW를 사용하면 크로스 플랫폼 윈도우 생성, 입력 처리, OpenGL 컨텍스트 관리 등을 간편하게 할 수 있습니다.
     */
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    /**
     * glfwWindowHint 함수는 GLFW 윈도우의 속성을 설정하는 데 사용됩니다.
     * 이 함수는 윈도우가 생성되기 전에 호출되어야 하며, 다양한 속성을 지정할 수 있습니다.
     * 예를 들어, OpenGL 버전, 프로파일, 윈도우 크기, 멀티샘플링 설정 등을 지정할 수 있습니다.
     * 위 코드에서는 OpenGL 컨텍스트의 주요 버전을 3으로, 부 버전을 3으로 설정하여 OpenGL 3.3을 사용하도록 지정하고 있습니다.
     */
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    /**
     * glfwCreateWindow 함수는 새로운 윈도우를 생성하는 데 사용됩니다.
     * 이 함수는 윈도우의 너비, 높이, 제목, 모니터(전체 화면 모드용), 공유 컨텍스트(다른 윈도우와 리소스를 공유할 때 사용)를 인자로 받습니다.
     * 성공적으로 윈도우가 생성되면 해당 윈도우에 대한 포인터를 반환하며, 실패할 경우 nullptr를 반환합니다.
     * 생성된 윈도우는 이후에 OpenGL 렌더링을 수행하는 데 사용됩니다.
     */
    GLFWwindow *window = glfwCreateWindow(800, 600, "GLFW Window", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    /**
     * glfwMakeContextCurrent 함수는 지정된 윈도우의 OpenGL 컨텍스트를 현재 스레드에 바인딩하는 데 사용됩니다.
     * 이 함수는 OpenGL 명령이 올바른 컨텍스트에서 실행되도록 보장합니다.
     */
    glfwMakeContextCurrent(window);

    /**
     * glfwSwapInterval 함수는 프레임 버퍼 스왑 간의 대기 시간을 설정하는 데 사용됩니다.
     * 인자로 전달된 값이 1이면, 화면 재생 빈도(모니터의 주사율)에 맞춰 버퍼 스왑이 이루어지도록 설정합니다.
     * 이는 화면 찢김 현상을 줄이고, GPU와 CPU의 부하를 줄이는 데 도움이 됩니다.
     * 0으로 설정하면 버퍼 스왑이 즉시 이루어지며, 이는 더 높은 프레임 속도를 제공할 수 있지만 화면 찢김 현상이 발생할 수 있습니다.
     */
    glfwSwapInterval(1); // Enable vsync

    /**
     * gladLoadGLLoader 함수는 OpenGL 함수 포인터를 로드하는 데 사용됩니다.
     * OpenGL은 다양한 확장 기능과 버전을 지원하기 때문에, 런타임 시점에 필요한 함수 포인터를 동적으로 로드해야 합니다.
     * 이 함수는 함수 포인터를 로드하는 데 필요한 로더 함수를 인자로 받습니다.
     * 일반적으로 GLFW와 같은 라이브러리에서 제공하는 함수 포인터 로더를 사용합니다.
     * 성공적으로 로드되면 true를 반환하며, 실패할 경우 false를 반환합니다.
     */
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    double lastTime = glfwGetTime();
    int frames = 0;

    while (!glfwWindowShouldClose(window))
    {
        /**
         * glfwPollEvents 함수는 이벤트 처리를 위해 호출됩니다.
         * 이 함수는 윈도우 시스템에서 발생한 이벤트(예: 키보드 입력, 마우스 움직임, 윈도우 크기 변경 등)를 폴링하여 처리합니다.
         * 이벤트 큐에 있는 모든 이벤트를 처리하고, 콜백 함수를 호출하여 적절한 동작을 수행합니다.
         * 이 함수는 일반적으로 메인 루프 내에서 주기적으로 호출되어야 합니다.
         */
        glfwPollEvents();

        /**
         * glfwGetKey 함수는 특정 키의 현재 상태를 확인하는 데 사용됩니다.
         * 이 함수는 윈도우와 키 코드를 인자로 받아, 해당 키가 눌렸는지, 떼어졌는지, 혹은 유지되고 있는지를 반환합니다.
         * 반환 값은 GLFW_PRESS, GLFW_RELEASE, GLFW_REPEAT 중 하나입니다.
         * 위 코드에서는 ESCAPE 키가 눌렸는지 확인하고, 눌렸다면 윈도우를 닫도록 설정하고 있습니다.
         */
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        /**
         * glfwPollEvents에서 이벤트 큐를 처리하면서, 내부적으로 마우스와 키보드 이벤트의 입력 상태를 갱신합니다.
         * 따라서 glfwPollEvents를 호출한 후에 glfwGetKey나 glfwGetMouseButton 함수를 호출하면,
         * 최신 입력 상태를 얻을 수 있습니다. 만약 glfwPollEvents를 호출하지 않으면,
         * 이전 상태가 유지되어 정확한 입력 상태를 반영하지 못할 수 있습니다.
         */

        /**
         * glfwGetFramebufferSize 함수는 지정된 윈도우의 프레임버퍼 크기를 가져오는 데 사용됩니다.
         * 프레임버퍼는 실제로 렌더링이 이루어지는 버퍼로, 윈도우 크기와 다를 수 있습니다(특히 고해상도 디스플레이에서).
         * 이 함수는 윈도우와 두 개의 정수 포인터를 인자로 받아, 프레임버퍼의 너비와 높이를 해당 포인터에 저장합니다.
         * 이를 통해 렌더링 시 올바른 뷰포트 크기를 설정할 수 있습니다.
         */
        int fbw, fbh;
        glfwGetFramebufferSize(window, &fbw, &fbh);

        /**
         * glViewport 함수는 OpenGL 렌더링에서 뷰포트의 크기와 위치를 설정하는 데 사용됩니다.
         * 뷰포트는 렌더링 결과가 화면에 표시되는 영역을 정의합니다.
         * 이 함수는 뷰포트의 왼쪽 하단 모서리의 x, y 좌표와 너비, 높이를 인자로 받습니다.
         */
        glViewport(0, 0, fbw, fbh);

        /**
         * glClearColor 함수는 OpenGL에서 화면을 지울 때 사용할 색상을 설정하는 데 사용됩니다.
         * 이 함수는 빨강, 초록, 파랑, 알파(투명도) 값을 인자로 받아, 이후 glClear 함수가 호출될 때 이 색상으로 화면이 지워지도록 합니다.
         * 값은 0.0f에서 1.0f 사이의 부동 소수점 값이어야 합니다.
         */
        glClearColor(0.1f, 0.2f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        /**
         * glfwSwapBuffers 함수는 더블 버퍼링을 사용하는 경우, 앞서 렌더링한 내용을 화면에 표시하는 데 사용됩니다.
         * 더블 버퍼링은 화면 깜빡임을 줄이기 위해 두 개의 버퍼(앞 버퍼와 뒤 버퍼)를 사용하는 기술입니다.
         * glClear와 같은 렌더링 명령은 뒤 버퍼에 수행되며, glfwSwapBuffers를 호출하면 뒤 버퍼와 앞 버퍼가 교환되어 렌더링 결과가 화면에 표시됩니다.
         */
        glfwSwapBuffers(window);

        frames++;
        double currentTime = glfwGetTime();
        if (currentTime - lastTime >= 1.0)
        {
            std::cout << "FPS: " << frames << std::endl;
            frames = 0;
            lastTime = currentTime;
        }
    }

    /**
     * glfwDestroyWindow 함수는 지정된 윈도우를 파괴하는 데 사용됩니다.
     * 이 함수는 윈도우와 관련된 모든 리소스를 해제하고, 윈도우를 닫습니다.
     * 윈도우가 더 이상 필요하지 않을 때 호출되어야 하며, 이후에는 해당 윈도우 포인터를 사용하면 안 됩니다.
     */
    glfwDestroyWindow(window);

    /**
     * glfwTerminate 함수는 GLFW 라이브러리를 종료하는 데 사용됩니다.
     * 이 함수는 GLFW가 사용한 모든 리소스를 해제하고, 라이브러리를 정리합니다.
     * 프로그램이 더 이상 GLFW를 사용하지 않을 때 호출되어야 하며, 이후에는 GLFW 함수를 호출하면 안 됩니다.
     */
    glfwTerminate();

        return 0;
}