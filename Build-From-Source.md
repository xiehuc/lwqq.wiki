Build On Windows
----------------

### instruction ###

* 支持程序：安装windows版本的[cmake](http://www.cmake.org/files/v2.8/cmake-2.8.11.2-win32-x86.exe)和[mingw32](http://sourceforge.net/projects/mingw/files/latest/download?source=files),并且设置好环境变量.

* 异步的支持：Windows平台上不支持libev，所以可以使用替代的libuv或者是完全禁用异步。如果是要在其它程序中引用liblwqq库，还可以通过async_impl.h使用其它的异步库。详见API。

### prepare ###

使用一个文件夹作为编译的根目录，作为`lwqq_root`,并且,从github上下载lwqq的源代码.放在`lwqq_root/lwqq`下面

建立`lwqq_root/win32-dev`文件夹作为存放依赖的目录。

* 从[这里](http://curl.haxx.se/download/libcurl-7.19.3-win32-ssl-msvc.zip)下载libcurl,并且解压之后放在`win32-dev/libcurl`目录下面

* 从[这里](http://www.sqlite.org/2013/sqlite-dll-win32-x86-3071700.zip)下载sqlite3,并且解压之后放在`win32-dev/sqlite`目录下面

* 从网上下载zlib的编译好的包(搜索gunwin32/zlib),并且解压之后放在`win32-dev/zlib`目录下面

### build ###

打开一个Mingw Shell(也被称作MSYS),然后打开`lwqq_root/lwqq`目录,输入：

    mkdir build;
    cd build;
    cmake .. -G "MSYS Makefiles" -DWIN32_LIBS_DIR=`lwqq_root/win32-dev` -DWITHOUT_ASYNC=On -DWITH_LIBEV=Off -DWITH_LIBUV=Off
    make

然后就可以在`build/lib`目录下找到liblwqq.dll，以及在`build/src`目录下面找到lwqq-cli.exe了.