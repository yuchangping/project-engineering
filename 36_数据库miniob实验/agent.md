# Agent Rules for This MiniOB Project

This file contains durable project rules for future coding agents and collaborators. Keep it stable: do not add one-off task notes, temporary status, changing deadlines, copied third-party documentation, or already-completed checklist items here.

## Project Context

- Project: OceanBase MiniOB training project, targeting `miniob-2025` tasks.
- Main language: C++.
- Build system: CMake + Make inside the MiniOB Docker/Linux development environment.
- Runtime tools: `observer` server and `obclient` client.
- Main work areas: SQL parser/resolver, logical and physical operators, executor, table/storage engine, transaction interfaces, record/index/LSM storage.

## Stable Reference Materials

- Use local course files in this folder as project context before making plans:
  - `要求.txt`
  - `工作完成情况.docx`
  - `数据库内核实验一、miniOB_basic实验环境.pdf`
  - `基于MiniOB的数据库管理系统内核实现.pdf`
  - `MiniOB实验解析（1）.pptx`
  - `MiniOB实验解析（2）-update.pptx`
  - `drop_table题目解析.pptx`
  - `MiniOB实验解析-join+tables.ppt`
- Use MiniOB official documentation and OceanBase training/forum links only as references. Do not paste large third-party document content into repository files.

## Code Style

- Follow existing MiniOB C++ style in nearby files before introducing new patterns.
- Prefer small, local changes in the module that owns the behavior.
- Reuse existing statement/operator/table/transaction abstractions instead of adding parallel execution paths.
- Use existing `RC` error handling conventions and existing logging macros.
- Keep comments short and useful; avoid narrating obvious code.
- Avoid broad refactors while solving a training task.
- Keep parser, resolver, optimizer, executor, and storage responsibilities separated.

## Implementation Rules

- For new SQL syntax or types, update the parser layer first, then resolver/statement, then plan/operator, then storage/execution as needed.
- For DDL such as `drop table`, verify both in-memory metadata and on-disk resources are handled.
- For DML such as `update`, prefer existing transaction/table APIs and preserve record/index consistency.
- For record modification, use `FieldMeta` offset and length carefully; never write by guessed byte positions.
- For `date`, keep validation strict and make comparison order match date order.
- For `join`, start with the simplest correct nested loop join unless an existing local abstraction already provides better behavior.
- For LSM table support, compare behavior against normal table paths and keep public table/transaction semantics aligned.

## Known Pitfalls

- `lsm_table` failures may come from storage engine behavior even when SQL logic is correct.
- Parser changes can require generated files or a full rebuild before runtime behavior changes.
- Updating indexed fields can break index consistency if old index entries are not maintained.
- Dropping a table must also account for indexes and engine-specific files.
- Field name ambiguity in multi-table queries must be handled deliberately.
- Training platform output matching may be sensitive to column order, formatting, and error behavior.
- Do not rely only on happy-path SQL; each task needs invalid input and boundary tests.

## Common Commands

Run these inside the MiniOB Docker/Linux environment unless the local setup says otherwise.

```bash
mkdir -p build
cd build
cmake -DDEBUG=ON ..
make
```

```bash
./build/bin/observer -s /root/miniob-test.sock -f ./etc/observer.ini
```

```bash
./build/bin/obclient -s /root/miniob-test.sock
```

```bash
ps aux | grep observer
```

## Testing Expectations

- Before changing code, reproduce the failing SQL locally when possible.
- After each task, run basic smoke tests plus focused tests for the touched feature.
- Always retest ordinary tables and LSM tables when storage or transaction code changes.
- For parser or type-system changes, test valid syntax, invalid syntax, valid values, invalid values, and comparisons.
- For drop/update/date/join tasks, keep a small manual SQL script or recorded SQL sequence for regression.
- Confirm behavior locally before submitting to the OceanBase training platform.

## What Not To Put Here

- Do not add current sprint status or today's plan.
- Do not add training platform scores or screenshots.
- Do not add copied forum/tutorial content.
- Do not add temporary debugging notes.
- Do not add secrets, tokens, account names, or private repository credentials.
- Do not add instructions that apply only to a single completed request.
