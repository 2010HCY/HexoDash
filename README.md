# HexoDash

一个用于 Hexo 博客的 GUI 命令助手，通过 GUI 页面快速完成新建文章、运行生成、部署和预览等常用操作，轻松无脑。
绿色版单文件程序，体积仅 72.0 KB (73,728 字节)，UPX 压缩后仅 49.0 KB (50,176 字节).

## 功能

1. 快速新建文章、草稿、页面
2. 快速运行组合命令，如生成页面、预览页面
3. 支持带上尾部参数进行调试

博文链接：[HexoDash](https://hcyhub.com/%E7%BC%96%E7%A8%8B/HexoDash)

[![立即下载](./images/Download.svg)](https://github.com/2010HCY/HexoDash/releases/latest/download/HexoDash.exe)

## 软件页面

![主界面](./images/主界面.png)

![尾部参数大全](./images/尾部参数大全.png)

![日志输出](./images/日志输出.png)

## 手动编译

需要安装 MSYS2 UCRT64 编译环境

资源编译

```
windres --codepage=65001 -i HexoDash.rc -O coff -o build/HexoDash-res.o
```

编译程序

```
gcc -std=c17 -finput-charset=UTF-8 -O3 -flto -fuse-linker-plugin -fno-fat-lto-objects \
  -march=x86-64 -mtune=generic \
  -fomit-frame-pointer -ffunction-sections -fdata-sections \
  -fstack-protector-strong -fno-ident -DNDEBUG \
  -DUNICODE -D_UNICODE -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 -D_WIN32_IE=0x0600 \
  -Wall -Wextra -Wpedantic \
  -municode -mwindows \
  -Wl,--gc-sections -Wl,--strip-all -Wl,--dynamicbase -Wl,--nxcompat \
  -Wl,--high-entropy-va -Wl,--no-insert-timestamp \
  -static -static-libgcc \
  -o dist/HexoDash.exe src/HexoDash.c build/HexoDash-res.o \
  -lcomctl32 -luser32 -lgdi32
```

## 尾部参数大全

| **Hexo 全局参数**   |                          |
| ------------------- | ------------------------ |
| `--config`          | 自定义配置文件的路径     |
| `--cwd`             | 指定 Hexo 网站的根目录   |
| `--debug`           | 启用调试模式输出日志     |
| `--draft`           | 包含草稿文件生成页面     |
| `--safe`            | 安全模式不加载插件脚本   |
| `--silent`          | 静默运行隐藏输出信息     |
| **New (新建)**      |                          |
| `--path`            | 自定义新建内容文件路径   |
| `--replace`         | 强制替换现有文件         |
| `--slug`            | 自定义文章 URL 部分      |
| **Generate (生成)** |                          |
| `--deploy`          | 生成完成后执行部署       |
| `--watch`           | 监听并自动重新生成       |
| `--force`           | 忽略文件缓存重新生成页面 |
| `--bail`            | 遇到未处理异常中止       |
| **Deploy (部署)**   |                          |
| `--generate`        | 部署前先生成静态文件     |
| **Server (服务器)** |                          |
| `--port`            | 指定运行端口             |
| `--host`            | 指定运行IP               |
| `--static`          | 禁用监听文件变化         |
| `--log`             | 启用日志，输出事件信息   |