// In-memory store. When you need persistence, replace it with hand-written
// SQL (D1, bun:sqlite) or `resource()`, not an ORM (see CLAUDE.md).
// Only `list` and `add` are called from outside.

export class MessagesRepo
	items: { id: number; text: string; at: number }[] = []

	list()
		[...@items]

	add(text: string)
		item := { id: @items.length + 1, text, at: Date.now() }
		@items.unshift item
		item
