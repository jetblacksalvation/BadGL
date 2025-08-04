cmake -S . -B build && (cd build && make all) &&(cd build && ./BAD_GL)
is how to build.
# Dependancies 
this code depends on cmake, g++ (or msvc), python(for findPackage? and jinja2 must be install for it), vcpkg, and a big brain (optional)