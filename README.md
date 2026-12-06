# tasks

> 存储任务于 `.tasks` 文件夹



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
