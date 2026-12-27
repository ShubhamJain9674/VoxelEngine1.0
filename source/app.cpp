#include "app.h"



// hint to use discrete GPU when possible.
extern "C"
{
    __declspec(dllexport) unsigned long NvOptimusEnablement = 1;

    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}

internal void FramebufferResizeCallback(GLFWwindow* window, int width, int height)
{
    GLCall(glViewport(0, 0, width, height));
}

internal void CloseProgram(GLFWwindow* window)
{
    
    glfwSetWindowShouldClose(window, GL_TRUE); 
}


void App::HandleKeys(GLFWwindow* window, int key,int code,int action,int mode)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        CloseProgram(window);
    }

    if (key >= 0 && key <= 1024)
    {
        if (action == GLFW_PRESS)
        {
            App::_keys[key] = true;
        }
        else if (action == GLFW_RELEASE)
        {
            App::_keys[key] = false;
        }
    }
}

void App::HandleMouse(GLFWwindow* window, double xPos, double yPos)
{
    if (_mouseFirstMoved)
    {
        _lastMouseX = xPos;
        _lastMouseY = yPos;
        _mouseFirstMoved = false;
    }

    _mouseXChange = xPos - _lastMouseX;
    _mouseYChange = _lastMouseY - yPos;

    _lastMouseX = xPos;
    _lastMouseY = yPos;
}




App::App()
{

}


bool App::Init()
{
    if (!glfwInit())
    {
        return false;
    }
    
    _window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, APP_NAME, NULL, NULL);

    if (!_window)
    {
        glfwTerminate();
        return false;
    }

    //TODO : understand this context versioning.
    //TODO : CHECK what happens if i use heigher version of opengl and glsl
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    glfwMakeContextCurrent(_window);

    unsigned int err = glewInit();

    if (err != GLEW_OK)
    {
        std::cout << "Error: " << glewGetErrorString(err) << std::endl;        glfwTerminate();
        return false;
    }

    std::cout << "GLEW version : " << glewGetString(GLEW_VERSION)
        << std::endl;

    glfwSetInputMode(
        _window,
        GLFW_CURSOR,
        GLFW_CURSOR_DISABLED
    );

    std::cout << "OpenGL Vendor: "
        << glGetString(GL_VENDOR) << '\n';

    std::cout << "GPU Renderer: "
        << glGetString(GL_RENDERER) << '\n';

    std::cout << "OpenGL Version: "
        << glGetString(GL_VERSION) << '\n';

    std::cout << "GLSL Version: "
        << glGetString(GL_SHADING_LANGUAGE_VERSION) << '\n';


    // framebuffer
    int fbwidth, fbheight;
    glfwGetFramebufferSize(_window, &fbwidth, &fbheight);

    GLCall(glViewport(0, 0,fbwidth,fbheight));

    // callbacks setup
    glfwSetFramebufferSizeCallback(_window, FramebufferResizeCallback);

    glfwSetWindowCloseCallback(_window, CloseProgram);

    glfwSetCursorPosCallback(_window, HandleMouse);

    glfwSetKeyCallback(_window, HandleKeys);

    glfwSwapInterval(1);

    // TEMP
    _blockDataManager = std::make_unique<BlockDataManager>();


    _camera = std::make_unique<Camera>(
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, 1.0f, 0.0f),
            -90.0f,
            0.0f,
            15.0f,
            0.5f
        );

    // projection init.

    GLCall(glEnable(GL_DEPTH_TEST));
    //GLCall(glEnable(GL_CULL_FACE));

    GLCall(glFrontFace(GL_CCW));
    //GLCall(glCullFace(GL_BACK));
    
    // learn projection math : https://www.songho.ca/opengl/gl_projectionmatrix.html
    _renderData.projection = glm::perspective(glm::radians(_fov),
        GetAspectRatio(),
        _nearClip,
        _farClip
    );


    _worldDataGenerator = std::make_unique<WorldDataGenerator>(*_blockDataManager);
    _chunkManager = std::make_unique<ChunkManager>(*_blockDataManager,*_worldDataGenerator,*_camera);

    //_testChunk = std::make_unique<Chunk>(0, 0, 0, 100, 2, 100, *t_blockDataManager);
    //_testChunk->Init();
    //_testChunk->GenerateGeometry();
    //_testChunk->DispatchData();


    return true;
}

void App::Run()
{
    while (!glfwWindowShouldClose(_window))
    {
        double now = TimeManager::GetTimeS();
        _deltaTime = now - _lastTime;
        _lastTime = now;

        _timeElapsed += _deltaTime;

        if (_timeElapsed >= FRAME_DELTA)
        {
            _timeElapsed -= FRAME_DELTA;
            Update(FRAME_DELTA);
        }

        Render();

    }
}


/*DeltaTime in s.*/
void App::Update(double DeltaTime)
{
    glfwPollEvents();

    _camera->MouseControl(GetMouseXDelta(),GetMouseYDelta());
    _camera->KeyControl(_keys, DeltaTime);

    _chunkManager->Update(DeltaTime);

    WireFrameRenderHandler();
}


void App::Render()
{
    GLCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT));
    GLCall(glClearColor(0.509f, 0.784f, 0.898f, 1.0f));


    // this data needs to be updated by objects for now its set to 1.
    // for each object based on position rotation scale etc appropriate transformation 
    // matrices need to be multiplied.
    _renderData.model = glm::mat4(1.0f);
    _renderData.view = _camera->CalculateViewMatrix();



    _blockDataManager->UseShader();
    _blockDataManager->UseTexture();

    /*glm::vec3 chunkcoord = _testChunk->GetWorldCoords();
    _renderData.model = glm::translate(_renderData.model, chunkcoord);*/

    _chunkManager->Draw(_renderData);

    //_blockDataManager->UpdateUniformData(_renderData);

    //_testChunk->Draw();
    GLCall(glUseProgram(0));


    glfwSwapBuffers(_window);
}

float App::GetAspectRatio()
{
    int bufferWidth;
    int bufferHeight;

    glfwGetFramebufferSize(_window, &bufferWidth, &bufferHeight);
    return ((float)bufferWidth) / ((float)bufferHeight);
}

void App::Cleanup()
{
    glfwTerminate();
    
    // cleanup resources
}

float App::GetMouseXDelta()
{
    float temp = _mouseXChange;
    _mouseXChange = 0.0f;
    return temp;
}

float App::GetMouseYDelta()
{
    float temp = _mouseYChange;
    _mouseYChange = 0.0f;
    return temp;
}

void App::WireFrameRenderHandler()
{
    
    if (_keys[GLFW_KEY_F5] && _wireframe_trigger_press)
    {
        _wireframe_trigger_press = false;
        if (!_wireframe_render)
        {
            GLCall(glPolygonMode(GL_FRONT_AND_BACK, GL_LINE));
        }
        else
        {
            GLCall(glPolygonMode(GL_FRONT_AND_BACK, GL_FILL));
        }
        _wireframe_render = !_wireframe_render;
    }
    else if(!_keys[GLFW_KEY_F5]){
        _wireframe_trigger_press = true;
    }
}

App::~App()
{
    Cleanup();
}