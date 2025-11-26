# BackendAssignment

**基于 C++、Crow Web Framework、SQLite3 的后端服务**

本项目是一个采用 **Crow（C++ Web 框架）+ SQLite3 数据库（动态链接）**  
实现的简易后台服务器，用于完成课程作业中“注册 / 登录”相关功能。

---

## 功能概述

后端服务器提供 3 个 HTTP 接口：

### 1. `GET /hello`

- 用于测试服务是否正常运行  
- 返回 `"hello"`

### 2. `POST /resigner`

注册新用户  
请求体 JSON：

```json
{
  "name": "luxuan",
  "password": "114514",
  "info": "1919810"
}
```

成功返回：

`ok`

失败返回：

`failed`

### 3. `POST /login`

验证用户登录  
请求体 JSON：

```json
{ "name": "用户名", "password": "密码" }
```

成功返回用户 `info` 字段  
失败返回 `"failed"`

## 运行逻辑

首先需要保证`BackendAssignment.exe`与`sqlite3.dll`在同一根目录下 再运行

现对控制台输出的两种格式进行区分：

`[+]\[-]+[现行时间]`为首的输出由后端 C++ 代码主动输出，用作程序日志

`(现行时间)[INFO   ]`为首的输出是SQLite DLL的输出日志

当出现程序日志`数据库初始化成功`代表**数据库已创建**，此时运行程序根目录会生成`users.db`

当出现程序日志`Server running at http://127.0.0.1:11451`代表**服务器启动**

下面可以按上述`功能概述`中的接口信息进行测试
