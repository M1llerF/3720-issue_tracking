const createStore = (initialState) => {
  let state = initialState;
  const listeners = new Set();

  const get = () => state;
  const set = (next) => {
    state = typeof next === "function" ? next(state) : next;
    listeners.forEach((fn) => {
      try {
        fn(state);
      } catch (err) {
        console.error("Store subscriber failed", err);
      }
    });
  };
  const subscribe = (fn) => {
    listeners.add(fn);
    return () => listeners.delete(fn);
  };

  return { get, set, subscribe };
};

const normalizeDefinition = (tag) => {
  const label = (tag && (tag.label || tag.tag)) || "";
  return {
    id: tag && tag.id !== undefined ? tag.id : null,
    label,
    color: (tag && tag.color) || "#49a3d8"
  };
};

const tagStore = (() => {
  const store = createStore({
    definitions: []
  });

  const mergeDefinitions = (incoming = []) => {
    const map = new Map();
    store.get().definitions.forEach((def) => {
      const key = def.id !== null && def.id !== undefined ? `id:${def.id}` : `name:${def.label.toLowerCase()}`;
      map.set(key, def);
    });
    incoming.forEach((t) => {
      const norm = normalizeDefinition(t);
      const key =
        norm.id !== null && norm.id !== undefined
          ? `id:${norm.id}`
          : `name:${norm.label.toLowerCase()}`;
      map.set(key, norm);
    });
    store.set({ definitions: Array.from(map.values()) });
  };

  const removeDefinition = (id) => {
    const next = store
      .get()
      .definitions.filter((def) => def.id !== id);
    store.set({ definitions: next });
  };

  return {
    subscribe: store.subscribe,
    getState: store.get,
    setDefinitions: mergeDefinitions,
    upsertDefinition: (tag) => mergeDefinitions([tag]),
    removeDefinition
  };
})();

const issueStore = (() => {
  const store = createStore({ issues: [] });

  const setIssues = (issues = []) => store.set({ issues });
  const upsertIssue = (issue) => {
    if (!issue) return;
    const current = store.get().issues || [];
    const idx = current.findIndex((i) => i.rawId === issue.rawId);
    if (idx >= 0) {
      const next = [...current];
      next[idx] = { ...next[idx], ...issue };
      store.set({ issues: next });
    } else {
      store.set({ issues: [issue, ...current] });
    }
  };
  const removeIssue = (rawId) => {
    const current = store.get().issues || [];
    store.set({ issues: current.filter((i) => i.rawId !== rawId) });
  };
  const mapIssues = (fn) => {
    const current = store.get().issues || [];
    store.set({ issues: current.map(fn) });
  };

  return {
    subscribe: store.subscribe,
    getState: store.get,
    setIssues,
    upsertIssue,
    removeIssue,
    mapIssues
  };
})();

export { tagStore, issueStore };
