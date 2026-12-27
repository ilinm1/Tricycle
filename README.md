2D game engine/app framework thing, written using as little third-party libraries as possible (not really true), as a learning project.<br />

### Libraries:<br />
GLFW for OpenGL context creation.<br />
GLAD for loading OpenGL functions.<br />
PortAudio for audio I/O.<br />
stb_image for loading textures.<br />
stb_image_write for creating a texture atlas.<br />
stb_vorbis for loading OGG audio files.<br />
https://github.com/swansontec/map-macro/blob/master/map.h - map macros.<br />

### How to build and link (using CMake):<br />
TC's functionality is provided through several static libraries.<br />
<br />
1. Use "add_subdirectory" to add the TC's directory to your project.<br />
2. Use "target_link_libraries" to link some of the libraries listed below to your app.<br />
3. Add headers from "include/tc" to your app's include directories using "target_include_directories".<br />
<br />
"tc_graphics" - 2D graphics, widget based UIs.<br />
"tc_audio" - audio output.<br />
"tc_misc" - miscellaneous stuff, most notably the binary/JSON serializer, JSON parser, and the event system.<br />

### How to use:<br />
Headers from "include/tc" provide a comprehensive documentation for most of the functions.<br />
There's also several example programs in the "examples" folder (don't forget to copy the resources from that folder before running any examples).<br />
When using graphics/audio you first need to call the initialization function, then the main loop function, and finally the shutdown function.<br />
Main loop function blocks the current thread so you may want to move it to a different one, although graphics will only work on the main thread due to GLFW restrictions.<br />
