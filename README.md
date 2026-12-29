# Tag File Filter

使用tag过滤项目文件,默认产生基于路径名的tag

1. 解压zip文件到项目目录,使得godot可以找到该文件 `res://addons/tag_file_filter/plugin.cfg`.
2. 在项目设置,插件里启用该插件.
3. 打开底部的 **Tag File Filter** 面板并点击 **Scan UIDs**.
4. 点击右侧标签添加过滤. 右键点击移除标签. 双击文件会导航至原生文件系统.

## 实现

标签数据存储在 SQLite 数据库 `.godot/editor/tag_file_filter.db` 中。

面板布局缓存在 `.godot/editor/tag_file_filter.cfg`中。

## Documentation

[Usage Guide](doc/usage.md)
