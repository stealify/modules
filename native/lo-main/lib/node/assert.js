/**
 * @file assert.js
 * @description Lightweight Node.js-compatible assert module for lo and awesome-os runtimes.
 */

export function assert(condition, message) {
  if (!condition) {
    const err = new Error(typeof message === 'string' ? message : 'Assertion failed')
    err.name = 'AssertionError'
    throw err
  }
}

assert.ok = assert

assert.strictEqual = function strictEqual(actual, expected, message) {
  if (actual !== expected) {
    const err = new Error(message || `Expected ${JSON.stringify(expected)}, but got ${JSON.stringify(actual)}`)
    err.name = 'AssertionError'
    err.actual = actual
    err.expected = expected
    throw err
  }
}

assert.notStrictEqual = function notStrictEqual(actual, expected, message) {
  if (actual === expected) {
    const err = new Error(message || `Expected values not to be strictly equal: ${JSON.stringify(actual)}`)
    err.name = 'AssertionError'
    throw err
  }
}

assert.deepStrictEqual = function deepStrictEqual(actual, expected, message) {
  if (JSON.stringify(actual) !== JSON.stringify(expected)) {
    const err = new Error(message || `Expected deep equality: ${JSON.stringify(actual)} !== ${JSON.stringify(expected)}`)
    err.name = 'AssertionError'
    throw err
  }
}

export const ok = assert.ok
export const strictEqual = assert.strictEqual
export const notStrictEqual = assert.notStrictEqual
export const deepStrictEqual = assert.deepStrictEqual

export default assert
