# Silkit

[简体中文](README.md) · **English**

A cross-database workbench for MySQL / MariaDB / PostgreSQL / SQLite, on the Windows desktop.
Built with C++20 + Win32 + WebView2; the frontend is plain HTML/CSS/JS with no Node build step.

> `CODEPLAN.md` and `CHANGELOG.md` are currently available in Chinese only.

> Current version: **v1.0.6** (2026-12-21). Progress: **M0–M9 all delivered** — connections → object tree → CodeMirror SQL editor → streaming results (multi-result / EXPLAIN) → tabular data editing → table designer → history / snippets → CSV import, five streaming export formats, SQL dump → settings, safe mode and log redaction → release packaging. Since v1.0.2, new query tabs inherit the selected database, the query page has connection / database pickers, and completion covers tables and columns; v1.0.3 scopes columns to the FROM tables of the whole statement and shows their source path on the right; v1.0.4 removes the right-side label from keyword candidates; v1.0.5 adds a local SQLite end-to-end regression and three themes; v1.0.6 adopts the TauriCPP v1.2.0 frameless title bar (native drag/resize and work-area-constrained maximize) and adds automatic update checking with a download entry on the About page.
> The full plan and deviation log are in [CODEPLAN.md](CODEPLAN.md).

## Release Notes

| Version | Date | Type | Summary |
|---|---|---|---|
| **v1.0.6** | 2026-12-21 | Shell & About | Ported the TauriCPP v1.2.0 frameless title bar: front-end chrome, native drag / edge resize, work-area-constrained maximize, DWM rounded corners with a Win10 fallback, while preserving Silkit's themed background, startup focus, work-area sizing, single-instance title and in-page HTML5 drag & drop. The About page now checks emsoro.cn's `apps.json` in the background, shows the website link, fails silently and opens the download page after confirmation. See [CHANGELOG.md](CHANGELOG.md). |
| **v1.0.5** | 2026-11-16 | Tests & UI | Added a local SQLite end-to-end functional test covering index/view metadata, paging, filtering and search, cell inserts/updates/deletes with apply (transaction + rollback), CSV/JSON/SQL export and CSV import round-trip. Data-table tabs no longer show a meaningless dot; the dot only marks unsaved query changes. Added the Neon, Matrix and Mist themes. See [CHANGELOG.md](CHANGELOG.md). |
| **v1.0.4** | 2026-11-15 | Polish | Only source paths remain on the right of completion candidates (`db.table` for columns, database name for tables); keywords no longer show the `keyword` label and render just the name. `node tools/test_hint.js` grew to 46 checks. See [CHANGELOG.md](CHANGELOG.md). |
| **v1.0.3** | 2026-11-15 | Completion fix | Table references are parsed from the whole statement at the caret (split on semicolons), including a `FROM` clause that comes after the caret, so column candidates are limited to the tables actually used in the statement. Every candidate shows its source path on the right (column `employees.departments`, table `employees`, keyword `keyword`) and the `(table)` / `(view)` suffixes are gone. `node tools/test_hint.js` grew to 45 checks (the keyword label was removed in v1.0.4). See [CHANGELOG.md](CHANGELOG.md). |
| **v1.0.2** | 2026-11-15 | UX enhancement | New query tabs inherit the connection and database selected in the object tree and run `USE` automatically; the query page gains "Connection / Database" pickers that switch databases on change, with per-tab context persisted; SQL completion now offers keywords, tables/views and columns, including `table.` / `alias.` column lists and per-database metadata caching; fixed the query tab that appeared on startup and reappeared after being closed by introducing a closable empty state. Added two browser-free self-tests: `node tools/test_hint.js` (31 checks) and `node tools/test_tabs.js` (5 checks). See [CHANGELOG.md](CHANGELOG.md). |
| v1.0.1 | 2026-11-15 | Maintenance | Fixed a MariaDB Connector/C 3.4.5 connection failure against MySQL-protocol servers without TLS (e.g. SQLTiny) where SSL was still enforced even with `disable`; added a "Copy info" button to connection-failure error bars and toasts for one-click full diagnostics; upgraded the compiler standard to **C++20**; added a real-database E2E matrix with a one-command runner; removed the top-bar `M8` badge and the M8 connection status from the status bar, restyling the bottom-right version number as a small pill; unified all confirmation dialogs into themed in-app dialogs instead of native white system prompts. See [CHANGELOG.md](CHANGELOG.md). |
| v1.0.0 | 2026-11-14 | First stable release | M0–M9 all delivered; portable single-exe Windows release (`Silkit-1.0.0-win-x64.zip`) with built-in MySQL / MariaDB / PostgreSQL / SQLite drivers. |

> `project(Silkit VERSION ...)` in `CMakeLists.txt` is the single source of truth for the version; `vcpkg.json`, `src/app/version.h`, the status bar, the mock backend and this document all stay in sync, and the exe version resource is generated by CMake. Run `python tools/check_version.py` to verify consistency.

## Feature Overview

| Capability | Details |
|---|---|
| Connections | MySQL / MariaDB, PostgreSQL, SQLite; test connection, DPAPI-protected passwords, colors and groups, read-only mode |
| Object browsing | Databases / schemas / tables / views / functions / stored procedures / triggers; lazy loading, search, context menu, DDL viewer |
| Querying | Multi-tab editor, syntax highlighting, **keyword + table/view + column intelligent completion**, run current / selection / all, multiple result sets, EXPLAIN, cancel, history and snippets |
| Query context | New query tabs inherit the connection/database selected in the object tree and run `USE`; "Connection / Database" pickers in the editor toolbar switch databases automatically, and each tab remembers its own context |
| Empty workspace | No query tab is created on startup or after closing the last tab; an empty-state card is shown instead, and the closed state survives session restore |
| Result grid | Virtual scrolling, column resizing, sorting and filtering, TSV/CSV/JSON/INSERT copy, long text and BLOB viewer, export |
| Table data | Pagination, server-side filter and sort, inline insert/update/delete, transactional save and rollback, SQL preview, read-only protection without a primary key |
| Table design | Columns / indexes / foreign keys / table options, SQL preview and token-based execution, affected row count and risk warnings |
| Import / export | CSV import wizard, streaming CSV/JSON/SQL/Markdown/HTML export, whole-database / whole-table SQL dump, `.sql` file execution |
| Settings & security | Five themes, Chinese and English UI, safe-mode confirmation for dangerous statements, log redaction, crash logs, session restore |

### Support Matrix

| Engine | Connect | Query | Edit table data | Table designer | Import/export/dump | Validation |
|---|---|---|---|---|---|---|
| SQLite 3.45+ | ✅ | ✅ | ✅ | ✅ | ✅ | Automated tests all green |
| MySQL 8.x | ✅ | ✅ | ✅ | ✅ | ✅ | Verified against 8.4.13 |
| MariaDB 10.x / 11.x | ✅ | ✅ | ✅ | ✅ | ✅ | Shares the libmariadb driver; not deployed per minor version |
| PostgreSQL 13–18 | ✅ | ✅ | ✅ | ✅ | ✅ | Verified against 18.7 |

> Platform: Windows 10 1809+ / Windows 11 (x64). Requires the system Microsoft Edge WebView2 Runtime.

### Query Context & Intelligent Completion (v1.0.2 onwards, enhanced in v1.0.3 / v1.0.4)

- **Inherit the selected database**: after selecting a database, table or view in the object tree, "New Query" in the top bar, `+` in the tab bar, or `Ctrl+N` binds the new tab to that connection and database. If the session is on a different database, it runs `USE` (MySQL), `conn.set_database` (PostgreSQL reconnects, SQLite accepts attached databases only); the editor subtitle shows the active database.
- **Connection / Database pickers**: two dropdowns in the editor toolbar change the connection and database of the current tab at any time. Switching takes effect immediately (the completion cache is cleared and the object tree refreshed). Activating a tab or pressing `Ctrl+Enter` restores that tab's database if another tab has switched the session elsewhere. `database / schema / table` are persisted with session restore.
- **Intelligent completion**: candidates include SQL keywords, tables and views of the current database, and columns of tables found in `FROM / JOIN / UPDATE / INTO`. Typing `table.` or `alias.` shows **only** that table's columns (with type labels, inserted right after the dot); when the qualifier cannot be resolved to a real table the list is empty, so columns from other tables never leak in. A `database.` (or PostgreSQL `schema.`) qualifier right after `FROM / JOIN / UPDATE / INTO` lists the tables in that database instead. Candidates are grouped as "common keywords → tables → columns → uncommon keywords", so functions and engine-specific clauses never push table/column names off the first screen. Metadata is cached per `session | engine | database | schema` and invalidated on a database switch or DDL change; the first invocation fetches asynchronously without blocking typing. **v1.0.3**: table references come from the whole statement at the caret (semicolon-delimited, comments stripped), including a `FROM` written after the caret, so typing `d` in `SELECT departments.dept_no, d| FROM departments` offers `dept_name`; columns are limited to tables actually present in the statement. Only source paths show on the right — columns `employees.departments` (`schema.table` on PostgreSQL), tables `employees` — and the `(table)` / `(view)` suffixes after the name are gone; **v1.0.4**: keywords no longer show the `keyword` label, leaving the right side empty.
- **Self-test**: `node tools/test_hint.js` (browser-free, 46 checks) covers table/view names, dot column completion, aliases, per-database isolation, cache invalidation, schema propagation, plus regressions for a `FROM` clause after the caret, statement/comment isolation and right-aligned source paths.

### Empty Workspace State (fixed in v1.0.2)

Startup, a successful connection, and closing the last tab no longer spawn a query tab. The main area shows a "No open tabs" card with "New Query" / "Open SQL" buttons and a `Ctrl+N` hint, while the editor, results pane and splitter are hidden. The empty tab set is persisted with session restore, so the workspace stays closed after a restart; only an explicit new query, opening a `.sql` file, or dropping a file creates a tab. `node tools/test_tabs.js` (5 checks) locks this behaviour down and also covers closing a background tab without switching away from the active one.

## Release & Packaging (M9, delivered in v1.0.0)

- **Version info**: `CMakeLists.txt`, `vcpkg.json`, `src/app/version.h`, the status bar and the mock backend all read `1.0.6` (`1.0.0` in the initial release); the exe version resource is generated from `PROJECT_VERSION`, and `tools/check_version.py` verifies consistency.
- **Icon & window**: the exe embeds a multi-resolution `app_icon.ico` used in both title bar and taskbar sizes; the window title is "Silkit — Cross-Database Workbench".
- **About page**: shows version, data directory, log directory, config file and current log, with shortcuts to open the data / log directories; opening the page also starts a background update check and shows the website link, result and a download button that opens the page after confirmation.
- **License notices**: [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md) lists licenses and source URLs for TauriCPP, nlohmann/json, the WebView2 SDK, SQLite, libmariadb, libpq and CodeMirror.
- **Release package**: `tools/package.ps1` builds Release and produces `dist/Silkit-1.0.6-win-x64.zip` (exe + Chinese/English README + LICENSE + third-party notices); just unzip and run. The version in the archive name is read from `CMakeLists.txt`, so no manual sync is needed.
- **Validation**: CTest all green, contrast check passed, version consistency check passed; a clean Windows 11 VM smoke test is still pending manual execution (see checklist below).

## Release Acceptance Checklist

- [ ] Clean Windows 11 (with WebView2): unzip `dist/Silkit-1.0.6-win-x64.zip`, double-click `Silkit.exe`, it starts and shows the Bloom theme.
- [ ] Windows 10 without WebView2: startup shows the localized installation guide, and the app works after installing the runtime.
- [ ] Three-engine regression: SQLite file database, MySQL 8.x and PostgreSQL 13+ each complete connect → object tree → query → edit table data → design table → export / import.
- [ ] After restart, tabs, SQL and sidebar layout are restored; switching between all eight themes produces no white flash.
- [ ] Text and grid stay crisp at 200% scaling and when dragging across monitors.
- [ ] Read-only connections reject writes; with safe mode on, executing `DROP TABLE` requires a second confirmation.
- [ ] After selecting a table in another database, "New Query" shows that database in the editor subtitle and picker, and `SELECT DATABASE()` returns it.
- [ ] Switching the query-page database makes the next query hit the new database; switching tabs restores each tab's own database.
- [ ] Typing `table.` offers that table's columns (with types), `alias.` works too, and candidates refresh after a database switch.
- [ ] `node tools/test_hint.js` passes all 46 checks.
- [ ] `%APPDATA%\Silkit\logs` and `settings.json` contain no plaintext passwords.

## M0 Delivered

- A buildable single-file `Silkit.exe` (static CRT, only depends on the system WebView2 runtime)
- Asynchronous IPC: `ipc.call` returns immediately; a worker thread pool posts back `progress / result / error / cancelled` via `ipc.event`
- UI shell: top bar, object tree, SQL editor, result grid, message panel, status bar, draggable splitters
- Eight themes + top-bar switcher + shortcuts; theme and window background are persisted, no white flash on startup
- Config written atomically to `%APPDATA%\Silkit\settings.json`; daily logs under `%APPDATA%\Silkit\logs\`
- Self-test entry: "Self-test" in the top bar runs a 3-step async task that can be cancelled mid-run
- `tools/contrast_check.py`: validates key color pairs of all eight themes (WCAG 2.1)

## M1 Delivered

- **SQLite driver**: connection options (read-only / busy timeout / foreign keys / `journal_mode` allowlist / `init_sql`), parameterized execution, streaming batches, cross-thread cancellation, error position reporting
- **Session model**: one dedicated thread + task queue per connection; reconnect keeps `sessionId`, transaction state, runtime read-only switching, and the `session.closed` event
- **IPC commands**: `conn.*` (test/open/close/reconnect/ping/stats/set_database/set_readonly), `meta.*` (children/detail/ddl/search/refresh), `query.*` (execute/cancel/explain)
- **Query execution**: `sql_splitter` splits multi-statement SQL and runs it in order, `statement` / `batch` streaming events, error location, `continueOnError`, `maxRows` truncation
- **Frontend**: connection dialog and file picker, lazy-loaded object tree with context menu (reconnect, read-only), query tabs, virtual-scrolling result grid, TSV copy, long-text / BLOB cell viewer, recent queries
- **Security**: DPAPI password storage, redacted `conn.list`, driver-level write interception, identifier quoting and value parameterization
- **Tests**: `silkit_smoke` (pure logic / in-memory database / session) and `sqlite_driver` (driver robustness and session state regression), both run by CTest

## M8 Settings, Security & Polish Delivered

- **Settings panel**: opened from the top-bar gear, with six tabs (General / Editor / Query / Data Grid / Export / About). Language, animation, sidebar width, tab restore, dangerous-operation confirmation, editor font size / indent / wrapping / line numbers / completion, safe mode, max rows / batch size / history limit, page size / row height / NULL text, export encoding / delimiter / NULL literal are all configurable and take effect immediately on save.
- **Config recovery**: `settings.json.bak` is kept before every successful write; a corrupted main config is automatically restored from the backup and rewritten; "Restore defaults" resets in one click.
- **Safe mode**: on by default; `query.execute` and `query.execute_file` check every statement after splitting. `DROP / TRUNCATE / ALTER / GRANT / REVOKE / ATTACH / DETACH / VACUUM` or `UPDATE / DELETE` without `WHERE` return `confirm_required` plus a one-time token; the frontend lists the statements and asks for confirmation, and any change to the statements invalidates the token. Read-only connections still reject writes at the driver layer.
- **Logs & crashes**: all log writes are redacted (password/passwd/pwd/secret/token/api_key, etc.); unhandled exceptions write `%APPDATA%\Silkit\logs\crash-*.log` (version / time / exception code / address / thread); the About page can open the data and log directories directly.
- **Session restore**: restores the last active tab, editor scroll position, sidebar width and collapsed state; sidebar width supports dragging and keyboard adjustment.
- **Themes**: `contrast_check.py` passes all 125 color pairs across five themes (including dialogs, grid and editor tokens).
- **Keyboard & focus**: `Esc` closes settings; shortcuts do not fire while a dialog is open; `:focus-visible` rings cover buttons, inputs and splitters.
- **Tests**: CTest `m8` covers log redaction, settings backup / corruption recovery / reset, dangerous-statement detection and token stability.

## M7 Import / Export / Dump Delivered

- **CSV core**: `io/csv` parses RFC4180 (quote escaping, multi-line fields, CRLF/LF/CR) and quotes on write as needed; auto-detects `,` `;` `Tab` `|` delimiters.
- **Streaming export**: `io/exporter` supports CSV / JSON / SQL / Markdown / HTML with an internal 64KB buffer split on encoding boundaries; SQL emits a multi-value INSERT every 100 rows, JSON keeps numbers unquoted, maps NULL to `null` and binary to hex.
- **Export wizard**: the result-set toolbar and the object-tree context menu share the same dialog; format / encoding / delimiter / header / NULL literal are configurable, progress is reported live and cancellable; writes to `<path>.part` first and replaces the final file only on success, cleaning up automatically on cancel or failure.
- **CSV import wizard**: auto-detects encoding and delimiter after choosing a file and previews the first 20 rows; edit target column names per column (leave blank to skip), optional first-row header / empty-to-NULL / auto-create-table; batch INSERTs run in a transaction, and on failure it rolls back and replays row by row to locate the exact data row and file line number.
- **SQL file execution**: "Execute SQL file" in the toolbar runs statements one by one with `statement` events and progress, supporting continue-on-error and cancel.
- **SQL dump**: whole database or selected tables; schema (`CREATE TABLE` / indexes / foreign keys), data and `DROP TABLE IF EXISTS` can be toggled separately; also uses `.part` files and progress events.
- **Encodings**: UTF-8, UTF-8 BOM, UTF-16LE (with BOM and emoji surrogate pairs), GBK for import and export; without a BOM it validates UTF-8 legality and falls back to GBK when invalid.
- **Tests**: `test_io` (CTest `io`) covers CSV multi-line / quoting / detection, UTF-8↔GBK/UTF-16LE round trips, snippets of all five export formats, 1M-row streaming export, 100K-row import, error rollback with line location, cancel rollback, and dumping a whole SQLite database into an empty database.

## M6 Table Designer & DDL Delivered

- **Three-engine DDL generation**: `db/ddl_builder` generates CREATE / ALTER / DROP / TRUNCATE for SQLite / MySQL / PostgreSQL, covering columns, primary keys, auto-increment, defaults, comments, indexes, foreign keys and MySQL table options.
- **Table designer**: opened from "Design table" in the object tree or "Design" in the toolbar; columns / indexes / foreign keys can be added, removed and reordered, with options, type suggestions, SQL preview and warnings in separate panels; a dirty state prevents accidental closing.
- **Unified preview & token**: `ddl.preview` produces SQL plus an FNV-1a token, and `ddl.apply` verifies the token before executing; any change to the DDL invalidates it, and a failure returns the failing statement, the number of statements already executed and whether a rollback occurred.
- **Complete preview info**: the SQL preview includes affected row count (`0` for CREATE, actual count for DROP/TRUNCATE, "unknown" for ALTER) and risk warnings (dropped columns, shortened length, type change, tightened NOT NULL, possibly failing unique indexes, MySQL non-transactional DDL).
- **Identifier validation**: new table / column / index / foreign-key names are length-checked per engine and validated as UTF-8; control characters, quotes and semicolons are rejected.
- **Dangerous-operation confirmation**: dropping a table / truncating a table / dropping a database requires typing the object name; MySQL shows a non-rollbackable warning, while PG/SQLite use a transaction or savepoint.
- **SQLite limitation hints**: changing a column definition, primary key or foreign key explicitly says "not supported, rebuild the table" instead of silently degrading.
- **Database & object DDL**: create / drop databases for MySQL/PG; view / function / trigger definitions can be viewed as DDL in the detail panel and saved as `.sql`.
- **Tests**: CTest `ddl_builder` covers three-engine SQL generation, token invalidation and parameter validation; `sqlite_fixture` validates metadata, data and read-only protection of the `data/silkit_test.db` fixture and runs file-database DDL on a temporary copy; `integration_db` completes create table → alter table → rename → truncate → drop → create/drop database on an in-memory SQLite database, a real MySQL 8.4.13 and PostgreSQL 18.7. The fixture can be rebuilt with `python tools/make_test_db.py`.

## M5 Tabular Data Editing Delivered

- **Data grid**: double-click a table/view in the object tree to open an editable grid (`grid.js` virtual scrolling); pagination, sorting, search, filters (operator + value + AND combinations).
- **Row identity & read-only**: automatically detects a primary key / unique non-null index / SQLite `rowid`; tables without a safe row identifier become read-only with an explanation.
- **Inline-edit state machine**: insert rows, delete rows, edit cells; dirty cells / inserted / deleted rows are highlighted; toolbar for insert / delete / save / undo / refresh / exact row count.
- **Transactional save**: `table.apply` runs INSERT/UPDATE/DELETE in a transaction (SAVEPOINT if the connection is already in one); any failing statement rolls everything back and points to the failing row (`clientIndex`). An SQL preview is shown before saving.
- **Cell viewer**: double-click / right-click opens long text, JSON, image and HEX views with save-as.
- **Copy / export**: range selection, TSV copy, SQL / INSERT copy formats.
- **End-to-end regression**: CTest `e2e_sqlite` chains index/view metadata, paging/sorting/filtering/search, `table.apply` transaction and rollback, CSV/JSON/SQL export and CSV import round-trip on a temporary SQLite file database — 67 assertions, no external services.
- **Validated against real servers on all three engines**: CRUD, unique-key conflict rollback and exact row count pass on MySQL 8.4.13 and PostgreSQL 18.7; `test_table_ops` (SQLite) covers per-engine SQL building and rollback.

## M4 Query Workspace Delivered

- **Editor**: CodeMirror 5 (vendored), SQL keyword / string / comment highlighting follows theme tokens; each tab has its own Doc (independent undo history, cursor and scroll).
- **Autocomplete**: `Ctrl+Space` or after typing 2 characters; tables / columns come from the `meta.children` metadata cache plus engine keywords.
- **Execution scope**: `Ctrl+Enter` runs all / selected text, `Ctrl+Shift+Enter` runs the statement at the cursor; the toolbar can switch the default scope.
- **Result panel**: sub-tabs for multiple result sets; one-click CSV/JSON export; execution plan (EXPLAIN) sub-tab with all three dialects; error location in the message panel.
- **Files**: open / save / save-as `.sql` (`Ctrl+S`), drag-and-drop supported; backend `app.read_file` / `app.save_file` restrict to text extensions ≤16MB.
- **History / snippets**: 5,000 history entries + 200 snippets, searchable, click to refill / insert, written to both localStorage and settings.json.
- **Formatting**: lightweight SQL formatter (`Shift+Alt+F` or toolbar) — uppercases reserved words, breaks on main clauses, indents parentheses, wraps comma lists.

## M2 / M3 Delivered and Validated Against Real Servers

- **MySQL / MariaDB**: static `libmariadb`; connection (SSL / charset / timeout / read-only), `mysql_use_result` streaming, prepared-statement parameterization, `KILL QUERY` cancellation, `information_schema` metadata and `SHOW CREATE` DDL, friendly error-code hints.
- **PostgreSQL**: static `libpq`; `PQconnectdbParams` (`search_path`, `bytea_output=hex`), `PQsetSingleRowMode` single-row streaming, `PQsendQueryParams` parameterization, `PQcancel` cancellation, `pg_catalog` metadata, `pg_get_*def` DDL with simplified catalog reconstruction, SQLSTATE error mapping.
- **Shared**: `db/engine_dialect.*` centralizes type mapping / error hints / metadata SQL; `ipc/commands_meta_engine.*` dispatches `meta.*` per engine while the SQLite path stays unchanged; `conn.set_database` uses `USE` / reconnect / ATTACH depending on the engine.
- **Frontend**: engine selector in the connection dialog, MySQL/PG form (host / port / user / password / database / schema / charset / SSL / timeout / init SQL), DPAPI password storage, test connection; the object tree shows engine badges and passes `schema` through.
- **Tests**: `engine_dialect` (types / errors / SQL generation, no server needed), `integration_db` (connects to real servers via `SILKIT_MYSQL_*` / `SILKIT_PG_*` environment variables, skipped when unset), `e2e_real_db` (14 checks × 2 engines against real databases; optional `SSL-01~03` covers MySQL-protocol servers that do not advertise `CLIENT_SSL`, enabled with `--mysql-nossl-host`). Run everything with `python tools/e2e_runner.py`; see `CODEPLAN.md` §12.4 / §12.9.
- **Connection failure diagnostics**: "Copy info" at the right edge of the error bar and the error toast copies the full error (code / SQLSTATE / detail / hint) plus connection context, without the password. When MySQL reports `2026 TLS/SSL error`, follow the hint and set "Charset / SSL" to `disable` (or keep `prefer` to downgrade automatically).

> Validation record: MySQL 8.4.13 and PostgreSQL 18.7 both passed end-to-end checks for connect, `SELECT 1`, object tree (databases / folders / tables / columns / details / search / DDL), cancellation and error hints (against locally installed MySQL 8.4.13 and PostgreSQL 18; the status bar previously showed the PG version as `18.0.7`, now fixed to `18.7`).
> Known gaps: PG table DDL is a simplified catalog reconstruction and differs from `pg_dump --schema-only`; MariaDB 11 and PostgreSQL 13–16 were not deployed per version (same driver path); the type matrix and performance validation (5,000 tables / 1,000-table metadata) are not measured yet.

## Build

### Requirements

| Dependency | Version / notes |
|---|---|
| Windows | 10 1809+ / 11 |
| Visual Studio | 2022 (Desktop development with C++, must support `/std:c++20`) |
| C++ standard | C++20 (`CMAKE_CXX_STANDARD 20`, `CMAKE_CXX_EXTENSIONS OFF`) |
| CMake | 3.21+ |
| vcpkg | Installed at `C:\vcpkg`, or set `VCPKG_ROOT` |
| Python | 3.8+ (frontend resource packing, contrast check) |
| WebView2 Runtime | Built into Win11; install the Evergreen Runtime on Win10 |

Install the vcpkg dependencies once:

```powershell
C:\vcpkg\vcpkg.exe install webview2:x64-windows-static sqlite3:x64-windows-static `
    libmariadb:x64-windows-static libpq:x64-windows-static --classic
```

> The `builtin-baseline` in `vcpkg.json` is pinned to a commit that exists in the current vcpkg tree (`ef7dbf94…`). `build.ps1` reuses the vcpkg mode of an existing `build/` directory; a fresh build directory also reuses dependencies already installed in classic mode (`-DVCPKG_MANIFEST_MODE=OFF`), with no manual switching. To force manifest mode, run with `-Clean` and delete `build/CMakeCache.txt` first.

### Compile

```powershell
# Release, embed frontend resources, and run CTest
.\build.ps1

# Clean rebuild
.\build.ps1 -Clean

# Skip tests / debug the frontend (resources not embedded, loaded from ./frontend)
.\build.ps1 -SkipTests
.\build.ps1 -DevMode
```

Output: `build\Release\Silkit.exe`.

### Release Package

```powershell
# Build Release, run CTest and produce dist/Silkit-1.0.6-win-x64.zip
.\tools\package.ps1

# Skip tests / only package an existing build
.\tools\package.ps1 -SkipTests
.\tools\package.ps1 -SkipBuild
```

Version consistency check:

```powershell
python tools\check_version.py
```

### Contrast Check

```powershell
python tools\contrast_check.py      # show only failures and the summary
python tools\contrast_check.py -v   # show all 125 pairs
node tools\test_hint.js             # browser-free completion self-test (46 checks)
node tools\test_tabs.js             # tab empty-state regression self-test (5 checks)
```

## Keyboard Shortcuts

| Shortcut | Action |
|---|---|
| `Ctrl+N` | New query (inherits the connection/database selected in the object tree) |
| `Ctrl+Space` | Trigger keyword / table / column completion manually |
| `Ctrl+Shift+T` | Open / close the theme panel |
| `Ctrl+Shift+L` | Toggle current light theme ↔ Noir (remembers the last light theme) |
| `1`–`5` | Quick-select the Nth theme while the theme panel is open |
| `↑` / `↓` / `Enter` | Navigate / apply in the theme panel |
| `Esc` | Close the theme panel; cancel a running self-test when no panel is open |
| `Ctrl+B` | Collapse / expand the sidebar |
| `F12` | WebView2 DevTools (Debug builds) |

## Themes

| id | Name | Mode | Accent |
|---|---|---|---|
| `bloom` | Bloom (morning cherry) | Light (default) | `#C2255C` |
| `noir` | Noir (night cherry) | Dark | `#F06595` |
| `lilac` | Lilac | Light | `#6A45EC` |
| `mocha` | Mocha | Light | `#96563D` |
| `mint` | Mint | Light | `#237668` |
| `neon` | Neon Blue | Light | `#0A66C2` |
| `mist` | Mist | Light | `#0B63B8` |
| `matrix` | Pine | Light | `#157A4D` |

Theme files contain only CSS variables; component styles reference semantic tokens (`--bg-0`, `--text`, `--accent`, …).
To add a theme, copy `frontend/css/themes/bloom.css`, change the variables, and register it in `js/themes.js` and `src/ipc/commands.cpp`.

## Directory Layout

```
Silkit/
├─ src/
│  ├─ main.cpp                 # WinMain, single instance, window/router/config wiring
│  ├─ app/version.h            # Name and version
│  ├─ core/                    # Paths, logging, settings, profiles, DPAPI passwords
│  ├─ db/                      # Driver abstraction, SQL splitting/quoting/types, Session/Manager
│  │  └─ drivers/sqlite_driver.cpp
│  ├─ ipc/                     # AsyncRouter (worker pool) + app/conn/meta/query commands
│  └─ util/                    # base64, etc.
├─ frontend/
│  ├─ index.html               # Shell + first-frame anti-flash script
│  ├─ css/                     # tokens / base / layout / workbench + themes/*.css
│  └─ js/                      # bridge / api / state / themes / views / components / mock
├─ tests/                      # silkit_smoke + sqlite_driver + e2e_sqlite (CTest)
├─ tools/contrast_check.py     # WCAG contrast check
├─ TauriCPP/                   # Win32 + WebView2 framework (vendored)
├─ CODEPLAN.md                 # Full product / technical / milestone plan
├─ CMakeLists.txt
└─ build.ps1
```

## Architecture Notes

- **Never block the UI thread**: `Bridge::HandleInvoke` runs synchronously on the UI thread, so `ipc.call` only validates arguments and enqueues work; everything expensive goes to an `AsyncRouter` worker.
- **Event delivery**: workers post `Bridge::Emit("ipc.event", …)` into a JS queue, executed on the UI thread by `Window::ExecuteJsFromQueue`.
- **No white flash**: an inline script in `index.html` reads `localStorage` and sets `data-theme` before CSS loads; the C++ side sets the window class background brush and WebView2 `DefaultBackgroundColor` to the theme background at window creation.
- **Config**: `settings.set` recursively merges and writes atomically; the frontend only submits a patch.
- **Driver isolation**: `db/Connection` abstraction + `DriverRegistry`; the UI only knows the unified model, so M2/M3 only needed new drivers.
- **Session affinity**: one Session thread per connection, driver objects are never used across threads; `Cancel()` is designed separately to be callable cross-thread.
- **Streaming results**: `query.execute` emits `statement` / `batch` per statement, the first batch carries column metadata, and results are marked `truncated` once `maxRows` is reached.

## Known Limitations (v1.0.6)

- **Platform**: Windows desktop only, depends on the system WebView2 runtime; macOS / Linux are not supported yet.
- **Import / export / dump**: CSV import reads the whole file (256MB cap); SQL file execution reads the whole file (512MB cap) and then executes statement by statement, without chunked streaming; SQL dumps cover only table schema and data — save view / function / trigger definitions as `.sql` from the detail panel.
- **Dump compatibility**: PostgreSQL schema is reconstructed by `LoadDdlDefinition` and differs from `pg_dump` output; cross-engine restores need manual type-dialect adjustments.
- **Result streaming backpressure**: `query.ack` backpressure is not implemented; very large result sets rely on `maxRows` truncation, so explicitly limit returned rows.
- **PostgreSQL table DDL**: a simplified catalog reconstruction that differs from `pg_dump --schema-only`; editing view / function / trigger definitions means viewing the DDL in the detail panel and saving `.sql` manually — the table designer currently covers tables only.
- **Engine version coverage**: validated against real MySQL 8.4.13 and PostgreSQL 18.7; MariaDB 11 and PostgreSQL 13–16 were not deployed per version (shared driver path, not separately verified).
- **Performance validation**: large-scale scenarios such as 5,000 tables / 1,000-table metadata and the type matrix are not measured yet.
- **i18n**: Chinese and English cover the top bar, sidebar, editor toolbar, result tabs, status bar, settings and danger confirmations; dynamic text in the object tree, history, table designer and import/export dialogs is still Chinese and will be filled in gradually.
- **Session restore**: restores the active tab, editor scroll position and sidebar layout; scroll positions of the result grid and object tree are not persisted.
- **DPI**: the framework enables Per-Monitor V2; 100% / 150% were checked visually, but 200% scaling and multi-monitor switching are not documented yet.
- **Crash diagnostics**: only a text crash log is written, no minidump; no remote error reporting (local-first).
- **Remote connections**: SSH tunneling is not supported yet (planned for v1.1); direct connections require the database to be network-reachable.

> In DevMode, `frontend/` must sit next to the exe (or at `build\Release\..\..\frontend`).

## License

Silkit is released under the MIT license, see [LICENSE](LICENSE). The bundled TauriCPP framework remains copyright of its original authors.
Licenses and source URLs of third-party components (libmariadb LGPL-2.1, libpq, SQLite, CodeMirror, nlohmann/json, WebView2 SDK) are listed in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md).

