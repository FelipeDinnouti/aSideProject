# Cheat Sheet — Neovim (your setup)

> Generated from `~/.config/nvim` (Neovim 0.12.4, lazy.nvim).
> **Leader = `Space`**. When a keybind starts with `<leader>`, press Space first.
> Lost? `:map` lists everything, `:nmap <leader>` lists only leader binds.

**Plugins installed:** tokyonight (theme), nvim-tree (side panel), telescope (fuzzy find),
treesitter (syntax/folding), mason (LSP installer). LSP is Neovim's **built-in** LSP.
No autopairs, no linter plugin, no git-signs plugin — see the gotchas at the bottom.

---

## 1. The direct answers

### Visual mode
| Key | Does |
|---|---|
| `v` | visual, character-wise |
| `V` | visual, whole lines ← *most used* |
| `<C-v>` | visual, block (columns) |
| `Esc` / `v` again | leave visual |
| `>` `<` | indent / dedent selection (repeat with `.`) |
| `y` / `d` / `c` | yank / delete / change the selection |
| `J` | join selected lines |
| `:` | turns selection into a range (`:'<,'>s/old/new/g`) |

### Delete / cut / paste lines
Vim has no separate "cut" — **delete *is* cut** (it goes to the same register `p` pastes from).

| Key | Does |
|---|---|
| `dd` | delete (cut) the whole line |
| `3dd` | delete 3 lines |
| `yy` | yank (copy) the line |
| `3yy` | yank 3 lines |
| `p` | paste **below** / after cursor |
| `P` | paste **above** / before cursor |
| `x` | delete one character |
| `D` | delete from cursor to end of line |
| `C` | delete to end of line **and** enter insert |
| `cc` or `S` | clear the line, keep it, start typing |
| `u` / `<C-r>` | undo / redo (undo history survives restarts — `undofile` is on) |

In visual mode: select with `V`, then `d` to cut, `y` to copy, `p` to paste over the selection.

### Delete words
| Key | Does |
|---|---|
| `dw` | delete to the start of the next word |
| `de` | delete to the **end** of the word (usually what you want) |
| `diw` | delete the word, **leaving the space** ← cleanest |
| `daw` | delete the word **and** its trailing space |
| `db` | delete back one word |
| `cw` / `ciw` | change the word (delete + insert) |
| `d$` / `d0` | delete to end / start of line |
| `d}` | delete to next blank line (great for code blocks) |

Same with `c` instead of `d` to start typing immediately: `cw`, `ciw`, `caw`.

### Jump between words
| Key | Does |
|---|---|
| `w` / `b` | next / previous **word** start |
| `e` / `ge` | next / previous word **end** |
| `W` / `B` / `E` | same but WORD (stops only at whitespace — better for `foo->bar()`) |
| `*` / `#` | jump to next / previous occurrence of word under cursor |
| `n` / `N` | repeat that search forward / backward |
| `%` | jump to matching `(` `{` `[` |
| `f{char}` / `F{char}` | jump **onto** the next/previous `char` in the line |
| `t{char}` / `T{char}` | jump **just before** it |
| `;` / `,` | repeat last `f`/`t` forward / backward |
| `{` / `}` | previous / next blank line (paragraph) |
| `gg` / `G` | top / bottom of file |
| `:42` | go to line 42 |
| `<C-d>` / `<C-u>` | half page down / up |
| `<C-o>` / `<C-i>` | jump back / forward in jump history |
| `zz` / `zt` / `zb` | centre / top / bottom the cursor line on screen |

### Navigate the side panel (nvim-tree)
| Key | Does |
|---|---|
| `<leader>e` | toggle the tree |
| `<leader>E` | open the tree **on the current file** |
| `j` / `k` | move down / up |
| `<CR>` or `o` | open file / expand folder |
| `Tab` | preview (cursor stays in the tree) |
| `q` | close the tree |

Once the tree has focus, **`<C-k>` is NOT "window up"** — nvim-tree uses it for file info.
Use `<C-l>` to go right, `<C-h>` to come back.

### Create / delete / move files in the panel
| Key | Does |
|---|---|
| `a` | create — end the name with `/` to make a folder |
| `d` or `<Del>` | delete (asks to confirm) |
| `D` | move to trash instead of deleting |
| `r` | rename (this is how you "move" a file in place) |
| `gp` | **move** file/folder to another directory (paste-path prompt) |
| `x` | cut |
| `c` | copy |
| `p` | paste (after `x` or `c`) |
| `y` / `Y` / `gy` | copy name / relative path / absolute path |
| `R` | refresh tree |
| `H` | show/hide dotfiles |
| `g?` | **help — every tree keybind, right there** |

### Move between panels (splits)
Your config maps the easy ones globally:

| Key | Does |
|---|---|
| `<C-h>` `<C-j>` `<C-k>` `<C-l>` | go to split left / down / up / right |
| `:sp file` | horizontal split |
| `:vs file` | vertical split |
| `<C-w>w` | cycle to next split |
| `<C-w>=` | equalise split sizes |
| `<C-w>q` | close the split |

Remember: the side panel is just another split, so `<C-l>` from it puts you in the code.

### Linter for C++ and Rust
There is **no linter plugin** in your setup. Diagnostics come from the LSP servers:
`clangd` for C/C++ and `rust-analyzer` for Rust. That means errors appear as you type,
with no extra step.

| Key | Does |
|---|---|
| `]d` / `[d` | next / previous diagnostic |
| `<leader>dl` | dump **all** diagnostics into the location list, then `:lopen` to browse them |
| `K` | hover — type signature and docs for the symbol |
| `gd` | go to definition |
| `gr` | list all references |
| `<leader>ca` | code actions (clangd's fixes: add include, etc.) |
| `<leader>rn` | rename symbol across the project |
| `<leader>f` | **format** the buffer (clang-format for C++, rustfmt for Rust) |
| `<leader>b` | build: runs `cmake --build build --parallel` |

Check the servers are alive with `:checkhealth lsp`. If a file shows no diagnostics at all,
the server did not attach — usually a wrong root folder.

**C++ gotcha (important):** `clangd` is launched with `--compile-commands-dir=build`, so it
only understands your project if `build/compile_commands.json` exists. Generate it once:

```
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

Without that file you get no cross-file completion, no "go to definition", and mostly
no diagnostics. Rust needs no setup — it just needs a `Cargo.toml` above the file.

---

## 2. Files, buffers, searching

| Key | Does |
|---|---|
| `<leader>w` | save |
| `<leader>q` | quit |
| `:wq` / `:q!` | save+quit / quit without saving |
| `<leader>ff` | find files by name (telescope) |
| `<leader>fg` | grep the whole project (live) |
| `<leader>fb` | switch between open buffers |
| `<leader>fs` | jump to a symbol/function in the current file |
| `:bn` / `:bp` / `:bd` | next / previous / close buffer |
| `Esc` | clear search highlighting |

Inside telescope: `<C-j>`/`<C-k>` (or `<C-n>`/`<C-p>`) move, `<CR>` open, `<C-v>` vsplit,
`<C-x>` hsplit, `<Esc>` cancel.

---

## 3. Editing odds and ends

| Key | Does |
|---|---|
| `i` / `a` / `A` / `I` / `o` / `O` | insert before / after / end of line / line start / new line below / above |
| `gcc` | comment/uncomment the line (native, no plugin needed) |
| `gc` + motion | comment a range (`gc3j`, or `gc` in visual mode) |
| `~` | swap case of character |
| `>>` / `<<` | indent / dedent line |
| `J` | join line with the next |
| `r{char}` | replace one character |
| `R` | replace mode (overwrite as you type) |
| `za` / `zR` / `zM` | toggle fold / open all / close all (treesitter folding) |
| `:term` then `<C-\><C-n>` | open a terminal split / get back to normal mode |

**Relative line numbers are on** — that is what the left column shows. `12j` jumps down 12
lines, `5dd` deletes 5 lines, `d5j` deletes 5 lines down. That is the point of the numbers.

---

## 4. Gotchas in this config

- **Space is the leader.** A bare Space waits ~1s before acting, by design. Don't panic.
- `<C-k>` does two different things: window-up normally, *file info* inside the tree.
- No autopairs plugin — brackets and quotes are not closed for you.
- No linter plugin and no conform.nvim: `<leader>f` formats, the LSP diagnoses. Nothing else.
- Mason is installed but nothing is auto-installed; `:Mason` shows what you have.
- `swapfile` is off, so a crash loses unsaved changes. Save with `<leader>w` often.
- `<leader>b` builds in `build/` relative to Neovim's **current working directory**, so start
  nvim from the project root, not from inside `src/`.

---

## 5. The 10 keys to learn first

`<leader>e` · `<leader>ff` · `<leader>fg` · `V` + `d` · `dd` · `yy` + `p`
· `ciw` · `w`/`b` · `]d` · `<leader>w`

Everything else can wait. These cover ~80% of daily editing.
