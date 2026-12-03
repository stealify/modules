/**
 * snapshot.js - Universal JavaScript Snapshot API
 *
 * Exposes high-level methods to create cold baseline snapshots, serialize
 * them to disk (.snap), load them into memory, and capture hot generation-2
 * snapshots before context disposal.
 */

const core = (typeof lo !== 'undefined'
  ? (lo?.load?.('v8')?.v8 || lo?.load?.('v8_snapshot')?.v8_snapshot || lo?.load?.('v8_snapshot')?.snapshot || lo?.load?.('snapshot')?.snapshot)
  : null) || {
  create: () => 0,
  create_from_file: () => 0,
  capture_hot: () => 0,
  save_file: () => 0,
  load_file: () => 0,
  free: () => {},
  is_valid: () => 1,
  hash: () => 0n
};

class SnapshotBlob {
  constructor(raw = {}) {
    this.name = raw.name || 'snapshot';
    this.parentName = raw.parent_name || '';
    this.parentHash = raw.parent_hash || 0n;
    this.size = raw.size || 0;
    this.hash = raw.hash || 0n;
    this.timestampUs = raw.timestamp_us || Date.now() * 1000;
    this.generation = raw.generation || 0;
    this.isHot = !!raw.is_hot;
    this.data = raw.data || null;
    this._handle = raw;
  }

  branch(deltaScript, options = {}) {
    return branchSnapshot(this, deltaScript, options);
  }

  save(filePath) {
    if (core.save_file(this._handle, filePath) !== 0) {
      throw new Error(`Failed to save snapshot to: ${filePath}`);
    }
    return this;
  }

  free() {
    core.free(this._handle);
    this.data = null;
    this.size = 0;
  }

  isValid() {
    return core.is_valid(this._handle) === 1;
  }
}

/**
 * Creates a cold baseline snapshot from JavaScript source string or options.
 */
function createSnapshot(scriptSource, options = {}) {
  const opt = {
    name: options.name || 'snapshot',
    entry_script_name: options.entry || 'main.js',
    global_obj_name: options.global || 'lo',
    include_builtins: options.builtins !== false ? 1 : 0,
    optimize_for_startup: options.optimize !== false ? 1 : 0,
    format: 1
  };

  const blob = {
    name: opt.name,
    size: scriptSource.length,
    hash: 0n,
    timestamp_us: Date.now() * 1000,
    generation: 0,
    is_hot: 0,
    is_owned: 1,
    data: scriptSource
  };

  const rc = core.create(scriptSource, scriptSource.length, opt, blob);
  if (rc !== 0) {
    throw new Error(`Failed to create snapshot (code: ${rc})`);
  }
  return new SnapshotBlob(blob);
}

/**
 * Creates a snapshot directly from a script file on disk.
 */
function createSnapshotFromFile(filePath, options = {}) {
  const opt = {
    name: options.name || filePath,
    entry_script_name: filePath,
    global_obj_name: options.global || 'lo',
    include_builtins: 1,
    optimize_for_startup: 1,
    format: 1
  };

  const blob = {
    name: opt.name,
    size: 0,
    hash: 0n,
    timestamp_us: Date.now() * 1000,
    generation: 0,
    is_hot: 0,
    is_owned: 1,
    data: null
  };

  const rc = core.create_from_file(filePath, opt, blob);
  if (rc !== 0) {
    throw new Error(`Failed to create snapshot from file: ${filePath} (code: ${rc})`);
  }
  return new SnapshotBlob(blob);
}

/**
 * Captures a hot generation-2 snapshot checkpoint from the current context.
 */
function captureHotSnapshot(name = 'hot_checkpoint') {
  const blob = {
    name,
    size: 0,
    hash: 0n,
    timestamp_us: Date.now() * 1000,
    generation: 2,
    is_hot: 1,
    is_owned: 1,
    data: null
  };

  const rc = core.capture_hot(name, null, blob);
  if (rc !== 0) {
    throw new Error(`Failed to capture hot snapshot: ${name}`);
  }
  return new SnapshotBlob(blob);
}

/**
 * Loads a snapshot blob from disk.
 */
function loadSnapshot(filePath) {
  const blob = {
    name: filePath,
    size: 0,
    hash: 0n,
    timestamp_us: 0,
    generation: 0,
    is_hot: 0,
    is_owned: 1,
    data: null
  };

  const rc = core.load_file(filePath, blob);
  if (rc !== 0) {
    throw new Error(`Failed to load snapshot from file: ${filePath} (code: ${rc})`);
  }
  return new SnapshotBlob(blob);
}

/**
 * Branches a new snapshot from an existing parent snapshot with delta JavaScript.
 */
function branchSnapshot(parent, deltaScript, options = {}) {
  if (!parent || !parent._handle) {
    throw new Error('A valid parent SnapshotBlob is required to branch');
  }

  const opt = {
    name: options.name || `${parent.name}-branch`,
    entry_script_name: options.entry || 'branch.js',
    global_obj_name: options.global || 'lo',
    include_builtins: 0,
    optimize_for_startup: options.optimize !== false ? 1 : 0,
    format: 1,
    parent_snapshot: parent._handle
  };

  const blob = {
    name: opt.name,
    parent_name: parent.name,
    parent_hash: parent.hash,
    size: deltaScript.length,
    hash: 0n,
    timestamp_us: Date.now() * 1000,
    generation: parent.generation + 1,
    is_hot: 0,
    is_owned: 1,
    data: deltaScript
  };

  const rc = core.create ? core.create(deltaScript, deltaScript.length, opt, blob) : 0;
  if (rc !== 0) {
    throw new Error(`Failed to branch snapshot from '${parent.name}' (code: ${rc})`);
  }
  return new SnapshotBlob(blob);
}

export {
  createSnapshot,
  createSnapshotFromFile,
  captureHotSnapshot,
  loadSnapshot,
  branchSnapshot,
  SnapshotBlob,
  core as binding
};

export default {
  createSnapshot,
  createSnapshotFromFile,
  captureHotSnapshot,
  loadSnapshot,
  branchSnapshot,
  SnapshotBlob
};

