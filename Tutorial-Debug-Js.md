
本教程粗略的讲述一下如何使用Chromium来调试Webqq，并且对Webqq的工作流程进行简单的介绍

首先，打开chromium的`审查元素`面板，快捷键是`Ctrl+Shift+I`

![inspect-panel](graph/inspect-panel.png)

其中重要的几个,从右到左分别是:

* Network: 查看网络通信面板
* Sources: 查看Js源代码
* Console: Js交互式控制台

入门篇-使用Network选项卡查看交互
--------------------------------

首先切换到`Network`选项卡,然后我们执行WebQQ的登录过程,
同时会在选项卡中记录大量的通信过程.

Webqq就可以看作是所有网络通信的集合. 所以我们通过模仿这种过程,
像服务器发送同样的请求, 服务器无法分辨到底是从浏览器中发出的, 还
是从lwqq中发出的, 它都会返回同样的信息. 所以我们只需要处理这些信
息. 就可以重现WebQQ的所有功能了.

浏览器向服务器发送大量的请求, 其中很多都是无关紧要的. 但是有些则
是重要的通信内容. 一般能够从名称中区分出来: 比如`login2`,
`get_friend_info2`,`get_user_friends2`等等的. 

下面我们就以`get_user_friends2`来讲解. 选取之后, 右边会展开详细
内容:

![network-panel](graph/network-panel.png)

### Headers ###

在`Headers`面板中, 从上到下, 分别是请求, 请求头部, 表单数据, 响
应头部.

请求地址就是服务器网页地址, 直接拷贝该地址进源码中, 和服务器通讯  
请求方法分为POST和GET, 前者是在HTTP正文中带入参数, 后者是在URL中
带入参数.  
Cookie是记录状态的数据. 每个请求都必须带正确的Cookie服务器才会给
予正确的响应.  
Referer: 也是每一个请求都必须带正确的Referer, 服务器才会给出正确
的响应.  
在POST方法中, FormData的格式和GET的是一样的. 用key1=val1&key2=val2
的形式. 在写源代码时需要进行简单的转换. 
例如在这里就应该写为r={"h":"hello","hash":"CBC5C89A","vfwebqq":"..."}
可以看到,r数值是一个Json字符串. 其中这个hash的算法就经常的发生变动
很是恶心.

### Response ###

切换到`Preview`和`Response`面板,这两者的内容都是一样的. Preview可以
对大部分格式进行处理,以比较好的形式显示出来.而Resonpse则是显示的原
始的纯文本内容. 

![network-response](graph/network-response.png)

如果hash函数错误了,返回的内容就如同`{"retcode":50}`. 可以看到,大部分
服务器的响应都是Json格式. 内容非常的清晰.

接下来只要将各种请求集合起来, 解释其中的参数, 就完成了WebQQ协议的解析
了.非常简单

