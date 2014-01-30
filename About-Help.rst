==============
如何使用本帮助
==============

本帮助文档可以从下面的3个地方获取：

1.  lwqq 项目的 github 主页的 Wiki 页面
2.  编译时开启 ``Enable Docs`` 选项
3.  在源代码的doc目录中直接使用 ``make``


编译需要 sphinx 的支持，可以编译众多的格式。具体的参见 sphinx 的用法。

-----------------
如何编译中文版pdf
-----------------

编译中文版的pdf需要xelatex的支持，首先进入源代码的doc目录中:  

.. code-block:: bash

   $ make latex
   $ cd build/latex
   $ xelatex lwqq.tex
   $ xelatex lwqq.tex

即可编译出中文版的pdf文件（或者使用 ``latexmk -xelatex`` 一条命令，免于多次使用
``xelatex`` ）

