# C/C++ 线程池库

这是一个功能强大且轻量级的线程池实现，提供了纯 C 语言 API 和现代 C++ 封装。本项目提供了一种高效的方式来管理并发任务，支持任务队列、同步以及暂停/恢复功能。

## 特性

-   **双重接口**：
    -   **核心 C API**：符合 POSIX 标准，轻量级，易于集成。
    -   **C++ 封装**：现代 C++11 接口，支持 RAII、`std::function` 和异常安全。
-   **任务管理**：
    -   动态添加任务。
    -   等待所有任务完成。
-   **控制功能**：
    -   **暂停/恢复**：线程安全的机制，用于暂停和恢复工作线程（支持多个独立的线程池实例）。
    -   **优雅退出**：确保在销毁前完成所有正在运行的任务。
-   **跨平台**：专为符合 POSIX 标准的系统设计（Linux, macOS, Windows 上的 MinGW/WSL）。
-   **无外部依赖**：仅依赖标准库和 `pthread`。

## 项目结构

```
.
├── core/               # 核心 C 实现
│   ├── thpool.c        # 线程池逻辑 (POSIX threads)
│   └── thpool.h        # C API 头文件
├── CThreadPool.h       # 用于 C++ 集成的 C 兼容头文件
├── CPPThreadPool.h     # C++ 封装类头文件
├── CPPThreadPool.cpp   # C++ 封装实现
├── CMakeLists.txt      # CMake 构建配置
├── example.c           # C 使用示例
└── README.md           # 本文档
```

## 构建说明

本项目使用 CMake 进行构建。请确保已安装 CMake (3.10+) 和 C/C++ 编译器。

```bash
# 1. 创建构建目录
mkdir build
cd build

# 2. 配置项目
cmake ..

# 3. 构建
cmake --build .
```

这将生成：
-   `libthpool.a` (静态 C 库)
-   `libCPPThreadPool.a` (静态 C++ 库)
-   `example_c` (如果存在 `example.c`)
-   `example_cpp` (如果存在 `example_cpp.cpp`)

## 使用方法

### C API

使用 `CThreadPool.h` 或 `core/thpool.h`。

```c
#include "CThreadPool.h"
#include <stdio.h>

void task(void *arg){
    printf("Thread %u working on %d\n", (int)pthread_self(), (int)arg);
}

int main(){
    // 1. 初始化 4 个线程
    threadpool thpool = thpool_init(4);

    // 2. 添加任务
    int i;
    for (i=0; i<10; i++){
        thpool_add_work(thpool, task, (void*)(uintptr_t)i);
    }

    // 3. 等待任务完成
    thpool_wait(thpool);

    // 4. 销毁
    thpool_destroy(thpool);
    return 0;
}
```

### C++ API

使用 `CPPThreadPool.h`。

```cpp
#include "CPPThreadPool.h"
#include <iostream>

int main() {
    // 1. 初始化 4 个线程
    CPPThreadPool pool(4);

    // 2. 添加任务 (支持 lambda 和 std::function)
    for (int i = 0; i < 10; ++i) {
        pool.addTask([i] {
            std::cout << "Task " << i << " running" << std::endl;
        });
    }

    // 3. 等待完成
    pool.wait();

    // 4. 通过析构函数自动清理 (RAII)
    return 0;
}
```

## API 参考

### C 接口 (`CThreadPool.h` / `core/thpool.h`)

| 函数 | 描述 |
|----------|-------------|
| `thpool_init(int n)` | 创建一个包含 `n` 个线程的线程池。 |
| `thpool_add_work(pool, func, arg)` | 向队列添加函数 `func(arg)`。 |
| `thpool_wait(pool)` | 等待所有排队和正在运行的任务完成。 |
| `thpool_pause(pool)` | 暂停池中的所有工作线程。 |
| `thpool_resume(pool)` | 恢复所有暂停的工作线程。 |
| `thpool_destroy(pool)` | 销毁线程池并释放资源。 |
| `thpool_num_threads_working(pool)` | 获取当前活动线程的数量。 |

### C++ 接口 (`CPPThreadPool.h`)

| 方法 | 描述 |
|--------|-------------|
| `CPPThreadPool(int n)` | 构造函数。初始化包含 `n` 个线程的池。 |
| `~CPPThreadPool()` | 析构函数。等待任务并销毁池。 |
| `addTask(std::function<void()> task)` | 向队列添加可调用对象（函数、lambda）。 |
| `wait()` | 等待所有任务完成。 |
| `pause()` | 暂停任务执行。 |
| `resume()` | 恢复任务执行。 |
| `getWorkingThreadCount()` | 获取忙碌线程数。 |

## 注意事项

-   **线程安全**：暂停/恢复机制是特定于实例的。暂停一个池不会影响其他池。
-   **平台**：需要 `pthread`。在 Windows 上，请使用 MinGW 或 WSL。
