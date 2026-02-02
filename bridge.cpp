#include <iostream>
#include <vector>
#include <queue>
#include <cassert>
 
using namespace std;
 
// Abstraction (interface)
class RenderImpl
{
public:
    // destructor must be virtual and declared for pure class
    // otherwise it will throw linker errors
    virtual ~RenderImpl() = default;
    virtual void drawPoint(int x, int y, string color) = 0;
};
 
class OpenGLRenderer : public  RenderImpl
{
public:
    virtual ~OpenGLRenderer() {}
    virtual void drawPoint(int x, int y, string color) override
    {
        // imagine the OpenGL API only accepts float
        // int - > float conversions is OpenGLRenderer's responsibility
        cout << "Draw using OpenGL " << float(x) <<", " << float(y) << " : " << color << endl;
    }
};

class MetalRenderer : public  RenderImpl
{
public:
    virtual ~MetalRenderer() {}
    virtual void drawPoint(int x, int y, string color) override
    {
        // imagine the OpenGL API only accepts double
        // int - > double conversions is OpenGLRenderer's responsibility
        cout << "Draw using Metal " << double(x) <<", " << double(y) << " : " << color << endl;
    }
};

enum class Engine : size_t
{
    OPENGL = 0,
    METAL,
    // DIRECTX
};
 
class Renderer
{
    unique_ptr<RenderImpl> pRenderer;
public:
    void createRenderer(const Engine engine)
    {
        assert(pRenderer == nullptr);
        switch (engine)
        {
            case Engine::OPENGL:
                pRenderer = make_unique<OpenGLRenderer>();
                break;
            case Engine::METAL:
                pRenderer = make_unique<MetalRenderer>();
                break;
            default:
                assert(false);
                break;
        }
    }
    
    // Switch at runtime
    void switchRenderer(const Engine engine)
    {
        assert(pRenderer != nullptr);
        switch (engine)
        {
            case Engine::OPENGL:
                pRenderer = make_unique<OpenGLRenderer>();
                break;
            case Engine::METAL:
                pRenderer = make_unique<MetalRenderer>();
                break;
            default:
                assert(false);
                break;
        }
    }
    void drawPoint(int x, int y, string color){
        pRenderer->drawPoint(x, y, color);
    }
 
};
 
int main()
{
    Renderer r;
    r.createRenderer(Engine::OPENGL);
    r.drawPoint(0, 0, "red");
    r.switchRenderer(Engine::METAL);
    r.drawPoint(1, 1, "orange");

    return 0;
}