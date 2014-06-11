==============
简介
==============


项目简介
========

lwqq 库 是基于 webqq 设计的一套 c 语言函数库，提供python语言的绑定（暂定），

:Authors: 
   mathslinux <riegamaths@gmail.com>
   xiehuc     <xiehuc@gmail.com>

:Homepage: 
   https://github.com/mathslinux/lwqq
   https://github.com/xiehuc/lwqq

webqq 是 Tencent 公司的产品, 所有解释权在腾讯公司. lwqq是使用GPLv3协议的开源代
码库, 旨在为linux用户提供方便的桌面接口. 任何人不得使用lwqq用于商业用途, 任何人
不得使用lwqq用于法律权限以外的事情. lwqq遵守webqq的使用, webqq能干的事情lwqq也
能够完成, webqq不允许做的事情lwqq坚决不去使用特殊的方法去hack. 可以看做是一个
webqq的一个衍生. 

相关的项目:

+  `pidgin-lwqq <https://github.com/xiehuc/pidgin-lwqq>`_ : lwqq的官方pidgin接口
+  `kopete-qq <http://git.oschina.net/zhjun5337/kopete-qq>`_ : 基于lwqq的kopete接口
+  `qtqq <https://github.com/zhanlangsir/Qtqq>`_ : 基于qt的webqq协议实现, 带UI
+  `iqq  <https://github.com/im-qq/iqq>`_ : 基于java的webqq协议的UI实现
+  `webqq-core <https://github.com/im-qq/webqq-core>`_ : iqq使用的库实现
+  `libwebqq  <https://github.com/microcai/libwebqq>`_ : avbot使用的webqq协议实现, 基于boost
+  `dualx <https://github.com/Donkil/Dualx>`_ : 基于javascript的webqq协议实现, chrome接口, 带UI

如何获取帮助
=============

本帮助文档可以从下面的3个地方获取：

1.  lwqq 项目的 github 主页的 Wiki 页面
2.  编译时开启 ``Enable Docs`` 选项
3.  在源代码的doc目录中直接使用 ``make``

编译需要 sphinx 的支持，可以编译众多的格式。具体的参见 sphinx 的用法。

如何编译中文版pdf
------------------

编译中文版的pdf需要xelatex的支持，首先进入源代码的doc目录中:  

.. code-block:: bash

   $ make latex
   $ cd build/latex
   $ xelatex lwqq.tex
   $ xelatex lwqq.tex

即可编译出中文版的pdf文件（或者使用 ``latexmk -xelatex`` 一条命令，免于多次使用
``xelatex`` ）

或者直接一条语句: ``$make latexpdf`` , lwqq修改了sphinx的makefile文件, 使得能够
顺利的编译出pdf版本的文件.

pdf版本的排版精美, 文字美观, 特别适合当成书籍来阅读, 比如打印出来, 或者放在电子
阅读器中阅读. 体验更好.

本帮助的内容
-------------

本帮助的内容范围主要包括lwqq库的教程，设计思想。不包含API文档，不包含webqq协议
的说明, 不包含lwqq库的衍生项目等等
