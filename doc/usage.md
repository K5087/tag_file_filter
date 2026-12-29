# Tag File Filter

Find files across folders using tag. In Godot 4.8+, enable **Tag File Filter** under **Project → Project Settings → Plugins**.

## Scan and filter

Open **Tag File Filter** in the bottom panel. Click **Scan UIDs** and choose **Create Tags and Record**. Each new file with a Godot UID gets tags from its parent folders.

For example, click **sprites** and **.svg** on the right to find files like `res://art/sprites/hero.svg`.

![The sprites and .svg filters show eight files, with hero.svg and rogue.svg selected.](images/filter-files.png)

- Match **all** enabled tags and **any** enabled extension. Type to narrow results by path.
- Click a filter above or below the files to toggle it. Right-click to remove it.
- Double-click a file to locate it in **FileSystem**. Use **Ctrl + mouse wheel** to resize icons.

## Tag several files

1. Type `Character` in the top search box, press **Enter**, then click **Create**.
2. Click the new filter to disable it. The list is empty because no files have this tag yet.
3. Select `hero.svg` and `rogue.svg` with **Ctrl+click** (**Cmd+click** on macOS), then right-click either file.
4. Click **Character** under **Available Tags**, then **Apply**. To remove a tag, click it under **Assigned Tags** instead.

![The selected files share the art and sprites tags. Searching for Char shows Character on the right.](images/assign-tags.png)

## Edit a tag

Right-click a tag in the **Tags** library. Double-click the colored preview to rename it, then click **Save**. Higher priority numbers appear first.

![Tag Settings with the blue Character preview, color picker, priority and Delete Tag button.](images/tag-settings.png)

Run **Scan UIDs** again after adding, moving, or deleting files. Files that keep their UID retain their tags.

> **Clear Database Cache** erases custom tags and assignments. Back up `.godot/editor/tag_file_filter.db` first.
