# tasks

> 存储任务于 `.tasks` 文件夹


## 功能

| 子命令 | 功能 |
| --- | --- |
| `ls` | 查看任务 |
| `crt` | 创建任务 |
| `com` | 任务完成 |
| `uncom` | 任务未完成 |
| `del` | 删除任务 |



## 构建


使用 `CMake` 进行配置  

```bash
cmake -B build -S . 
```

构建可执行文件, 执行后在 `bin/` 目录即可发现 `tks` 可执行文件    

```bash
cmake --build build
```

若要使用 `ssh` 来拉取该项目所依赖的库, 在配置和构建之前, 输入下面的 `git` 命令  

```bash
git config --global url."git@github.com:".insteadOf "https://github.com/"
```

若要去除, 输入下面的命令  

```bash
git config --global --unset url."git@github.com:".insteadOf
```


## 使用

> 须确保没有 `tks` 的命令  

在该项目根目录下输入下面的命令后即可使用    

```bash
echo >> ~/.bashrc && echo "alias tks=\"$(pwd)/bin/tks\"" >> ~/.bashrc && . ~/.bashrc
```

> 

## 文档

| 文档 | 链接 |
| --- | --- |
| **使用文档** | [docs/user.md](docs/user.md) | 



