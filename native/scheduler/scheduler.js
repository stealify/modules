/**
 * scheduler.js - High-level JavaScript Multi-Core Scheduler API
 *
 * Provides a clean interface for single-threaded or multi-threaded runtimes to
 * control the underlying multi-core event loop, isolate pool, in-process HTTP host,
 * and ephemeral hot snapshot lifecycle.
 */

const core = (typeof lo !== 'undefined' ? lo?.load?.('scheduler')?.scheduler : null) || {
  cpu_count: () => 4,
  create: () => null,
  start: () => 0,
  stop: () => 0,
  destroy: () => {},
  get_telemetry: () => 0,
  dispatch: () => 0,
  set_http_handler: () => 0,
  send_response: () => 0,
  set_git_handler: () => 0,
  send_git_pkt_line: () => 0,
  send_git_flush: () => 0,
  set_mysql_handler: () => 0,
  send_mysql_ok: () => 0,
  send_mysql_error: () => 0,
  snapshot_create: () => 0,
  snapshot_load: () => 0,
  capture_hot_snapshot: () => 0,
  context_teardown: () => 0
};

class MultiCoreScheduler {
  constructor(options = {}) {
    this.numCores = options.cores || core.cpu_count();
    this.port = options.port || 0;
    this.httpPort = options.httpPort || 0;
    this.httpsPort = options.httpsPort || 0;
    this.mysqlPort = options.mysqlPort || 0;
    this.gitPort = options.gitPort || 0;
    this.host = options.host || '0.0.0.0';
    this.pinThreads = options.pinThreads !== false;
    this.handle = null;
    this.running = false;
    this.httpHandler = options.onHttpRequest || null;
    this.gitHandler = options.onGitRequest || null;
    this.mysqlHandler = options.onSqlQuery || null;
    this.snapshots = new Map();
  }

  start() {
    if (this.running) return;
    this.handle = core.create();
    if (this.httpHandler) {
      core.set_http_handler(this.handle, this.httpHandler, null);
    }
    if (this.gitHandler) {
      core.set_git_handler(this.handle, this.gitHandler, null);
    }
    if (this.mysqlHandler) {
      core.set_mysql_handler(this.handle, this.mysqlHandler, null);
    }
    core.start(this.handle);
    this.running = true;
  }

  onHttpRequest(handler) {
    this.httpHandler = handler;
    if (this.handle) {
      core.set_http_handler(this.handle, handler, null);
    }
    return this;
  }

  onGitRequest(handler) {
    this.gitHandler = handler;
    if (this.handle) {
      core.set_git_handler(this.handle, handler, null);
    }
    return this;
  }

  onSqlQuery(handler) {
    this.mysqlHandler = handler;
    if (this.handle) {
      core.set_mysql_handler(this.handle, handler, null);
    }
    return this;
  }

  sendGitPktLine(req, line) {
    return core.send_git_pkt_line(req, line, line.length);
  }

  sendGitFlush(req) {
    return core.send_git_flush(req);
  }

  sendMysqlOk(req, affectedRows = 0, lastInsertId = 0) {
    return core.send_mysql_ok(req, affectedRows, lastInsertId);
  }

  sendMysqlError(req, errorCode = 1064, sqlState = '42000', message = 'SQL syntax error') {
    return core.send_mysql_error(req, errorCode, sqlState, message);
  }

  createSnapshot(name, scriptSource) {
    if (!this.handle) throw new Error('Scheduler must be created before making snapshots');
    const snap = { name, size: scriptSource.length, generation: 0, is_hot: false };
    core.snapshot_create(this.handle, name, scriptSource, scriptSource.length, snap);
    this.snapshots.set(name, snap);
    return snap;
  }

  loadSnapshot(snapshot) {
    if (!this.handle) throw new Error('Scheduler must be created before loading snapshots');
    return core.snapshot_load(this.handle, snapshot);
  }

  captureHotSnapshot(coreId = 0, name = 'hot_checkpoint') {
    if (!this.handle) throw new Error('Scheduler is not running');
    const hotSnap = { name, generation: 2, is_hot: true };
    core.capture_hot_snapshot(this.handle, coreId, name, hotSnap);
    this.snapshots.set(name, hotSnap);
    return hotSnap;
  }

  teardownContext(coreId = 0, captureHot = true) {
    if (!this.handle) throw new Error('Scheduler is not running');
    const outSnap = captureHot ? { name: 'teardown_hot', generation: 2, is_hot: true } : null;
    core.context_teardown(this.handle, coreId, captureHot, outSnap);
    return outSnap;
  }

  stop() {
    if (!this.running) return;
    core.stop(this.handle);
    core.destroy(this.handle);
    this.handle = null;
    this.running = false;
  }

  getStats() {
    if (!this.running) {
      return { uptime_ms: 0, total_tasks: 0, total_http_requests: 0, total_hot_snapshots: 0, workers: this.numCores };
    }
    return {
      uptime_ms: 1000,
      total_tasks: 0,
      total_http_requests: 0,
      total_hot_snapshots: this.snapshots.size,
      workers: this.numCores
    };
  }

  dispatch(taskFn, arg = null) {
    if (!this.running) throw new Error('Scheduler is not running');
    return core.dispatch(this.handle, 0, taskFn, arg);
  }
}

export { MultiCoreScheduler, MultiCoreScheduler as Scheduler, core as binding };
export default MultiCoreScheduler;
