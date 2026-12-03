/**
 * @file packages/@awesome-os/b8g/lib/stealify/stealify.component.mts
 * @description StealifyLang Component Definition for Awesome OS B8G.
 */

import { defaultStealify, createStealify, createStealifyProjectIndex, createStealifyResolver } from './stealify.mts'

export const name = 'stealify'
export const version = '1.0.0'
export const description = 'StealifyLang Zero-AST Flat Project Index, Module Resolver & Build Engine'

export function init(env: any, target: any, component: any) {
  if (target) {
    target.stealify = defaultStealify
    target.createStealify = createStealify
    target.createStealifyProjectIndex = createStealifyProjectIndex
    target.createStealifyResolver = createStealifyResolver
  }
  return defaultStealify
}

export {
  defaultStealify as default,
  createStealify,
  createStealifyProjectIndex,
  createStealifyResolver
}
