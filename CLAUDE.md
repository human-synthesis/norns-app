# norns-app — agent guide

Starter template for Norns apps: SvelteKit + Svelte 5 with Pug + Civet (`.n` components, `.c` modules), the `@human-synthesis/norns` runtime (feature folders, DI container, `page` / `route` wrappers with valibot validation) and `@human-synthesis/norns-ui`.

## Layout

```
src/
  hooks.server.c                     boots the runtime; eager-loads src/lib/norns/*/server/module.c
  routes/+page.n, +page.server.c     the one-page demo (form action + list)
  routes/api/messages/+server.c      the same feature as a JSON / TRON endpoint
  lib/components/*.n                 app components (auto-imported by name)
  lib/norns/<feature>/
    server/module.c                  DI registrations — the only file boot() touches
    server/repo.c, service.c         data access, business logic (private to the feature)
    server/public.c                  the ONLY file routes / other features import
    shared/schema.c                  valibot schemas (importable from client and server)
tests/                               bun tests; tests/civet-loader.js lets bun import .c files
```

Add a feature by copying `src/lib/norns/messages/`. Import project code explicitly (`import { messages } from '$lib/norns/messages/server/public'`); only framework helpers (`page`, `route`, `boot`, `redirect`, `error`, `onMount`, `writable`, …) and components (`Btn`, `Form`, your `src/lib/components/*.n`) are auto-imported.

## Commands

```sh
bun run dev            # http://localhost:5173
bun run lint           # norns lint — Civet / Pug pitfall scan (templates + script blocks)
bun run check          # norns check — preprocess + compile every .n / .c; file:line:column errors
bun run build          # full Vite build
bun test               # tests/*.test.js (feature through the DI container)
bunx norns diag <file>            # JS that Civet emits for a .c / .n script
bunx norns diag --template <f.n>  # Svelte source the compiler sees after Pug / Civet / auto-import
bun run check:svelte   # svelte-check over .js / .ts / .svelte only — never reads .n / .c
```

## Working with norns (Civet + Pug + Svelte 5)

`.c` is Civet, `.n` is a Pug template plus a Civet `<script>`. **When Civet does not parse something, write that file in `.js`**; do not fight the parser.

**Look things up instead of reading files:**

```sh
bunx norns map [feature]     # what each feature offers, every route and who may use it
bunx norns ui [Component]    # props and an example
bunx norns diag <file>       # the JS Civet makes of it; --template for the Svelte markup of a .n
bunx norns review [commit]   # permissions, routes, SQL and public functions this change touches
bunx norns verify            # lint, check, tests, build; prints only what fails
```

**Syntax.** `x := 1` is const, `x .= 1` is let: `$state` you reassign needs `.=`. In Pug: `attr!="{expr}"`, text `{expr}`, `+if('a')` / `+elseif('b')` / `+else`, `+each('rows as row (row.id)')`, `+snippet('name', arg)`, `| {@render name(x)}`, `| {@html x}`. One element per line; a parse error shows on the line after the mistake. `norns lint` explains the other known traps when you hit one.

**What no tool tells you:**

- `raw: any` alone on a line is not a declaration: write `raw .= null` or `let raw: any = null`.
- `x = y if (a)[k]` calls `y`; name the condition first.
- A layout `load` does not protect form actions: SvelteKit runs `?/action` first. Use `can:` on the action or route.
- `page.actions` handlers get `{ input, container, event, user }`; route parameters are in `event.params`.
- `+page.server.c` actions take `formData`; JSON from `fetch` goes to a `+server.c` route.
- norns-ui `Tabs` renders only the active panel: fields on the others are not submitted. For a form, toggle `hidden` on your own panels.
- Bindings and secrets on Cloudflare: `import { env } from 'cloudflare:workers'`. Anything that resolves `db` is bound with `app.bind`, never `single`.
- There is no `svelte.config.js`: options go flat into `sveltekit(nornsConfig({ … }))` in `vite.config.js`. Keep `server.allowedHosts: true` there.
- `svelte-check` does not read `.n` or `.c`; `norns check` does.
- No ORM in apps, Drizzle included: hand-written SQL in `repo.c`, or `resource()`. Why: `resource()` already covers CRUD; SQL stays in one place; the schema has one source, the SQL files `norns migrate` runs; and `and` / `or` / `not` are Civet operators, so `import { and } from 'drizzle-orm'` does not parse. The `norns` drivers still support Drizzle for other projects.
- No `bcrypt` / `argon2` / `Bun.password` (`node:crypto` scrypt).
- `podman-compose restart` keeps old environment variables: `up -d --force-recreate <service>`.

**Done means:** `norns verify` passes, and you requested the changed route through `bun run dev` with `curl`, POST actions included (`-H 'Origin: http://localhost:5173' -H 'Accept: text/html'`).
