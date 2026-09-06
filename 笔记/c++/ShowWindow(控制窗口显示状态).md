`ShowWindow` 是 Windows API 中用于控制窗口显示状态的关键函数，其参数作用如下：

---

### **函数原型**
```cpp
BOOL ShowWindow(
  HWND hWnd,     // 目标窗口句柄
  int  nCmdShow  // 显示状态指令
);
```

---

### **参数详解**
#### 1. **`hWnd`**  
- **作用**：标识目标窗口的句柄，需为有效窗口对象。  
- **限制**：  
  - 若为 `NULL`，函数调用无效。  
  - 跨线程操作需使用 `ShowWindowAsync` 替代。  

#### 2. **`nCmdShow`**  
- **作用**：指定窗口的显示模式，支持以下预定义常量：  

| 值                      | 效果                                                                 |
|-------------------------|----------------------------------------------------------------------|
| `SW_HIDE` (0)           | 隐藏窗口并激活其他窗口。                                 |
| `SW_SHOWNORMAL` (1)     | 激活窗口并恢复原始尺寸（首次显示推荐）。                 |
| `SW_SHOWMINIMIZED` (2)  | 激活窗口并最小化。                                       |
| `SW_SHOWMAXIMIZED` (3)  | 激活窗口并最大化。                                       |
| `SW_SHOWNOACTIVATE` (4) | 显示窗口但不激活（保持当前焦点）。                       |
| `SW_RESTORE` (9)        | 恢复窗口至正常状态（等效于 `SW_SHOWNORMAL`）。           |
| `SW_FORCEMINIMIZE` (11) | 强制最小化（适用于挂起线程的窗口）。                        |



---

### **注意事项**
1. **首次调用**：若程序通过 `STARTUPINFO` 启动，首次调用会忽略 `nCmdShow` 参数。  
2. **消息触发**：除 `SW_SHOWNORMAL` 外，其他模式会发送 `WM_SHOWWINDOW` 消息。  
3. **动画延迟**：Windows 8.1+ 中 `SW_HIDE` 可能因动画效果延迟，建议用 `MoveWindow` 替代。  

---

### **示例代码**
```cpp
// 最小化当前窗口
ShowWindow(hWnd, SW_MINIMIZE);  // nCmdShow=6
```
