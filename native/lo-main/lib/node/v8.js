/**
 * node/v8.js - Node.js compatible v8 module for lo
 */

import v8, {
  getHeapStatistics,
  getHeapSpaceStatistics,
  writeHeapSnapshot,
  setFlagsFromString,
  cachedDataVersionTag,
  requestGarbageCollection,
  createSnapshot,
  createSnapshotFromFile,
  loadSnapshot,
  captureHotSnapshot,
  branchSnapshot,
  SnapshotBlob,
  snapshot,
  startupSnapshot
} from '../../../v8.js'

export {
  getHeapStatistics,
  getHeapSpaceStatistics,
  writeHeapSnapshot,
  setFlagsFromString,
  cachedDataVersionTag,
  requestGarbageCollection,
  createSnapshot,
  createSnapshotFromFile,
  loadSnapshot,
  captureHotSnapshot,
  branchSnapshot,
  SnapshotBlob,
  snapshot,
  startupSnapshot
}

export default v8
