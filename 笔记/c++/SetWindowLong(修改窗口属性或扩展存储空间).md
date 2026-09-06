`SetWindowLong` 是 Windows API 中用于修改窗口属性或扩展存储空间的关键函数，其参数作用如下：

---

### **函数原型**
```cpp
LONG SetWindowLong(
  HWND hWnd,      // 目标窗口句柄
  int  nIndex,    // 属性类型索引
  LONG dwNewLong  // 新属性值
);
```

---

### **参数详解**
#### 1. **`hWnd`**  
- **作用**：标识目标窗口的句柄，间接关联窗口所属类。  
- **关键限制**：  
  - 若修改 `GWL_WNDPROC`（窗口过程），调用线程必须与窗口所属进程相同。  
  - 无效句柄将导致函数失败，可通过 `GetLastError` 获取错误码。

#### 2. **`nIndex`**  
- **作用**：指定要修改的属性类型或内存偏移量。  
- **常用取值及含义**：  
  | 值               | 作用                                                                 |
  |------------------|----------------------------------------------------------------------|
  | `GWL_STYLE`      | 修改窗口基本样式（如 `WS_OVERLAPPEDWINDOW`）              |
  | `GWL_EXSTYLE`    | 修改窗口扩展样式（如 `WS_EX_LAYERED` 透明效果）           |
  | `GWL_WNDPROC`    | 替换窗口消息处理函数（需返回原函数地址供 `CallWindowProc` 链式调用） |
  | `GWL_USERDATA`   | 设置与窗口关联的32位自定义数据（初始值为0）               |
  | `GWL_HINSTANCE`  | 修改窗口所属应用程序实例句柄                                |
  | `GWL_ID`         | 设置子窗口标识符（顶级窗口无效）                            |

- **特殊场景**（对话框专用）：  
  - `DWL_DLGPROC`：修改对话框消息处理函数。  
  - `DWL_MSGRESULT`：设置对话框消息返回值。

#### 3. **`dwNewLong`**  
- **作用**：根据 `nIndex` 类型写入新值。  
- **典型用法**：  
  - **样式修改**：组合位标志（如 `WS_VISIBLE | WS_BORDER`）。  
  - **窗口过程替换**：需符合 `WNDPROC` 回调函数规范。  
  - **数据存储**：存储指针或句柄等自定义数据。

---

### **返回值与注意事项**
1. **返回值**：成功时返回修改前的原值，失败返回0（需检查 `GetLastError`）。  
2. **样式生效**：修改 `GWL_STYLE` 或 `GWL_EXSTYLE` 后需调用 `SetWindowPos` 并指定 `SWP_FRAMECHANGED` 刷新窗口。  
3. **64位兼容**：推荐使用 `SetWindowLongPtr` 替代，编译时自动映射为32/64位适配版本。  

---

### **示例场景**
#### 1. **启用窗口透明**
```cpp
SetWindowLong(hWnd, GWL_EXSTYLE, GetWindowLong(hWnd, GWL_EXSTYLE) | WS_EX_LAYERED);
```
- **说明**：添加 `WS_EX_LAYERED` 扩展样式以支持透明度调整。

#### 2. **子类化窗口（替换消息处理）**
```cpp
LONG_PTR oldProc = SetWindowLongPtr(hWnd, GWL_WNDPROC, (LONG_PTR)NewWindowProc);
```
- **关键点**：需保存原函数地址并通过 `CallWindowProc` 转发未处理消息。

