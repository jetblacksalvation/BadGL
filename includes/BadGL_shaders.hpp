#ifndef BADGL_SHADERS
#define BADGL_SHADERS
/*
    Will be Included in BadWindow
*/
#include "glad/gl.h"
#include <cstddef>
#include <variant>
#include <string>
#include <filesystem> // Correctly includes the definition of std::filesystem::path
#include <fstream>
#include <stdexcept> // Required for std::runtime_error
#include <unordered_map>
#ifdef _WIN32
#include <windows.h> // Or #include <winnt.h>

#include <fileapi.h>
#include <synchapi.h>
#include <Windef.h>
// Windows-specific code here
#else
// Non-Windows specific code here
#endif


/*
    https://registry.khronos.org/OpenGL-Refpages/gl4/html/glCreateShader.xhtml

GLuint glCreateShader(	GLenum shaderType);

Parameters
shaderType ->
Specifies the type of shader to be created. 
    Must be one of GL_COMPUTE_SHADER, GL_VERTEX_SHADER, 
        GL_TESS_CONTROL_SHADER, GL_TESS_EVALUATION_SHADER, 
        GL_GEOMETRY_SHADER, or GL_FRAGMENT_SHADER.

*/
namespace BadGL 
{
    enum BadShaderTypes : GLenum
    {
        ComputeShader = GL_COMPUTE_SHADER,
        VertexShader = GL_VERTEX_SHADER,
        TessEvalShader = GL_TESS_EVALUATION_SHADER,
        GeometryShader = GL_GEOMETRY_SHADER,
        FragmentShader = GL_FRAGMENT_SHADER,
        TessControlShader = GL_TESS_CONTROL_SHADER
    };
    struct ShaderSource
    {
        ShaderSource(std::filesystem::path p, BadShaderTypes t):source(p),type(t)
        {
            
        }
        std::filesystem::path source;
        BadShaderTypes type;
#ifdef _WIN32
        HANDLE fileEventHandle = 0;

#endif
    };

    class BadProgram
    {
        friend ShaderSource;
    public:
        enum Events
        {
            OnShaderUpdate,
        };
        using EventFunction = void(*)(Events);
        BadProgram()
        {

        }
        BadProgram(std::initializer_list<ShaderSource>s): fileSources(s)
        {

        }
        void CompileAllShaders()
        {
            shaderProgram = glCreateProgram();
            for (auto program : fileSources)
            {
                GLint shader = CompileShader(program.source, program.type);
                glAttachShader(shaderProgram, shader);
                glLinkProgram(shaderProgram);

            }

        };
        

        void InitializeShaderHotReload()
        {

            DWORD dwWaitStatus;
            TCHAR lpDrive[4];
            TCHAR lpFile[_MAX_FNAME];
            TCHAR lpExt[_MAX_EXT];
            for (auto& x : fileSources)
            {

#ifdef _WIN32
                x.source.parent_path()
                x.fileEventHandle = FindFirstChangeNotification(
                    x.source.string().c_str(),                         // directory to watch 
                    FALSE,                         // do not watch subtree 
                    FILE_NOTIFY_CHANGE_LAST_WRITE); // watch file name changes 
                if (x.fileEventHandle == INVALID_HANDLE_VALUE)
                {
                    LPSTR messageBuffer = nullptr;

                    //Ask Win32 to give us the string version of that message ID.
                    //The parameters we pass in, tell Win32 to create the buffer that holds the message for us (because we don't yet know how long the message string will be).
                    size_t size = FormatMessageA(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                        NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&messageBuffer, 0, NULL);

                    //Copy the error message into a std::string.
                    std::string message(messageBuffer, size);

                    //Free the Win32's string's buffer.
                    LocalFree(messageBuffer);
                    throw(std::runtime_error(message));
                }
#endif

            }
        }
        void HandleReload()
        {
            for (auto x : fileSources)
            {

                
#ifdef _WIN32
                DWORD dwWaitStatus = WaitForMultipleObjects(1, &x.fileEventHandle,
                    FALSE, INFINITE);
                std::find(fileSourceParents.begin(),fileSourceParents.end(),x.source.parent_path())
                
                if(x.source.parent_path() )
                switch (dwWaitStatus)
                {
                case WAIT_OBJECT_0:

                    // A file was created, renamed, or deleted in the directory.
                    // Refresh this directory and restart the notification.
                    CompileShader(x.source, x.type);
                    //RefreshDirectory(lpDir);
                    if (FindNextChangeNotification(x.fileEventHandle) == FALSE)
                    {
                        printf("\n ERROR: FindNextChangeNotification function failed.\n");
                    }
                    break;

                case WAIT_OBJECT_0 + 1:

                    // A directory was created, renamed, or deleted.
                    // Refresh the tree and restart the notification.
                    ;
                    //;
                    //if (FindNextChangeNotification(dwChangeHandles[1]) == FALSE)
                    //{
                    //    printf("\n ERROR: FindNextChangeNotification function failed.\n");
                    //    ExitProcess(GetLastError());
                    //}
                    //break;

                case WAIT_TIMEOUT:

                    // A timeout occurred, this would happen if some value other 
                    // than INFINITE is used in the Wait call and no changes occur.
                    // In a single-threaded environment you might not want an
                    // INFINITE wait.

                    printf("\nNo changes in the timeout period.\n");
                    break;

                default:
                    printf("\n ERROR: Unhandled dwWaitStatus.\n");
                    break;
                }
#endif
            }
            

        }
        //std::vector<ShaderSource> 
        //void RegisterEvent(Events e, EventFunction f) 
        //{
        //    eventMap[e] = f;
        //}
        GLuint shaderProgram = 0;

    private:
        std::vector<ShaderSource> fileSources;
        std::unordered_map<Events, EventFunction> eventMap;
#ifdef _WIN32

        std::unordered_map<std::filesystem::path,std::vector<>> fileSourceParents;
#endif
        GLint CompileShader(std::filesystem::path path, BadShaderTypes Type)
        {
            std::ifstream stream = std::ifstream(path);
            std::stringstream contents;
            if (stream) {

                contents << stream.rdbuf();
            }

            GLuint shader;
            if (!contents.str().empty())
                return 0;

            shader = glCreateShader(Type);
            glShaderSource(shader, 1, (GLchar* const*)contents.str().data(), NULL);
            glCompileShader(shader);
            return shader;
        };
        GLint CompileShader(std::string_view content, BadShaderTypes Type)
        {
            GLuint shader;
            if (!content.empty())
                return 0;

            shader = glCreateShader(Type);
            glShaderSource(shader, 1, (GLchar* const*)content.data(), NULL);
            glCompileShader(shader);
            return shader;
        };
    };
}


#endif