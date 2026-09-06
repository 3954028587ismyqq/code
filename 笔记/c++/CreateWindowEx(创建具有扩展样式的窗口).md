`CreateWindowEx` 是 Windows API 中用于创建具有扩展样式的窗口的核心函数，其参数作用如下：

---

### **函数原型**
```cpp
HWND CreateWindowEx(
  DWORD     dwExStyle,      // 扩展窗口样式
  LPCTSTR   lpClassName,    // 窗口类名
  LPCTSTR   lpWindowName,   // 窗口标题
  DWORD     dwStyle,        // 基础窗口样式
  int       x,              // 初始水平位置
  int       y,              // 初始垂直位置
  int       nWidth,         // 窗口宽度
  int       nHeight,        // 窗口高度
  HWND      hWndParent,     // 父窗口句柄
  HMENU     hMenu,          // 菜单句柄或子窗口ID
  HINSTANCE hInstance,      // 应用程序实例句柄
  LPVOID    lpParam         // 附加创建参数
);
```

---

### **参数详解**
#### 1. **`dwExStyle`**  
- **作用**：定义窗口的扩展样式（`WS_EX_*` 系列标志）。  
- **常用值**：  
  | 值                     | 效果                                                                 |
  |------------------------|----------------------------------------------------------------------|
  | `WS_EX_LAYERED`        | 启用分层窗口（支持透明度调整）                               |
  | `WS_EX_TOPMOST`        | 窗口永久置顶                                                 |
  | `WS_EX_CLIENTEDGE`     | 添加3D凹陷边框                                               |
  | `WS_EX_TRANSPARENT`    | 允许窗口背后的内容穿透显示                                      |
  | `WS_EX_TOOLWINDOW`     | 创建工具窗口（不显示在任务栏）                               |



#### 2. **`lpClassName`**  
- **作用**：指定窗口类名（字符串或原子值）。  
- **规则**：  
  - 必须与 `RegisterClassEx` 注册的类名一致。  
  - 预定义类名（如 `"BUTTON"`、`"EDIT"`）可直接使用。  

#### 3. **`lpWindowName`**  
- **作用**：设置窗口标题栏文本或控件显示文本。  
- **注意**：无标题栏窗口（如 `dwStyle` 不含 `WS_CAPTION`）可忽略此参数。  

#### 4. **`dwStyle`**  
- **作用**：控制窗口基础行为与外观（`WS_*` 系列标志）。  
- **关键值**：  
  | 值                 | 效果                                                                 |
  |--------------------|----------------------------------------------------------------------|
  | `WS_OVERLAPPED`    | 标准重叠窗口（含标题栏和边框）                               |
  | `WS_POPUP`         | 弹出式窗口（无父窗口）                                       |
  | `WS_CHILD`         | 创建子窗口（需指定父窗口）                                   |
  | `WS_VISIBLE`       | 窗口创建后立即显示                                           |
  | `WS_BORDER`        | 添加单线边框                                                 |

#### 5. **`x` 和 `y`**  
- **作用**：窗口左上角的初始坐标（屏幕或父窗口坐标系）。  
- **特殊值**：  
  - `CW_USEDEFAULT`：系统自动选择位置（仅层叠窗口有效）。  

#### 6. **`nWidth` 和 `nHeight`**  
- **作用**：窗口的初始宽度和高度（像素单位）。  
- **注意**：若设为 `CW_USEDEFAULT`，系统自动计算尺寸。  



#### 7. **`hWndParent`**  
- **作用**：指定父窗口句柄（子窗口必需）或所有者窗口句柄。  
- **特殊值**：  
  - `NULL`：创建顶级窗口。  
  - `HWND_MESSAGE`：创建消息窗口。  

#### 8. **`hMenu`**  
- **作用**：菜单句柄或子窗口标识符。  
- **规则**：  
  - 子窗口：传递整型ID（用于消息通知父窗口）。  
  - 顶级窗口：传递菜单资源句柄（`NULL` 表示无菜单）。  

#### 9. **`hInstance`**  
- **作用**：关联的应用程序实例句柄（通常为 `WinMain` 参数）。  

#### 10. **`lpParam`**  
- **作用**：传递给窗口 `WM_CREATE` 消息的附加数据指针。  
- **典型用法**：  
  - 通过 `CREATESTRUCT` 结构传递初始化参数。  

---

### **注意事项**
1. **扩展样式限制**：部分 `WS_EX_*` 样式不可组合（如 `WS_EX_CONTEXTHELP` 与最大化按钮互斥）。  
2. **64位兼容性**：建议使用 `CreateWindowExW`（Unicode版本）避免编码问题。  
3. **错误处理**：失败时返回 `NULL`，需调用 `GetLastError` 获取原因。  

---

### **示例代码**
```cpp
// 创建一个置顶的透明窗口
HWND hWnd = CreateWindowEx(
    WS_EX_LAYERED | WS_EX_TOPMOST,  // 扩展样式
    "MyWindowClass",                // 类名
    "透明窗口示例",                 // 标题
    WS_OVERLAPPEDWINDOW,            // 基础样式
    100, 100, 400, 300,             // 位置和大小
    NULL, NULL, hInstance, NULL     // 父窗口、菜单等
);
```
