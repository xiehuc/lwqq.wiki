================
python bindings
================

make & install
---------------

在正常编译完之后, build目录下会自动生成setup.py文件. 
制作egg文件可以使用 ``make python``, 或者::

   $ python setup.py bdist_egg
   $ easy_install dist/<egg file>

另外也可以直接安装到系统目录中::

   $ python setup.py install

或者制作egg文件::


lwqq-cli.py
-------------

自0.4.0 版本之后, 安装python绑定之后会自动在系统的bin目录安装 lwqq-cli.py 来代
替原有的lwqq-cli. 因为python的开发更快更容易. 所以可以方便的增加许多功能.

1.  设置输出等级: ``lwqq-cli.py -vvv`` 
2.  执行缓存数据库: ``lwqq-cli.py --make-cache``
    这项功能能够避免在执行pidgin的时候缓存数据库容易崩溃的问题.
