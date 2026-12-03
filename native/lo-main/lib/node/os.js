import platformUtil from '../../../platform.js';

const osName = platformUtil.os;

export const platform = () => platformUtil.isWin ? 'win32' : (osName === 'mac' ? 'darwin' : 'linux');
export const arch = () => platformUtil.arch;
export const homedir = () => (globalThis.process?.env?.USERPROFILE || globalThis.process?.env?.HOME || (typeof lo !== 'undefined' && lo.getenv && (lo.getenv('USERPROFILE') || lo.getenv('HOME')))) || '.';
export const tmpdir = () => (globalThis.process?.env?.TEMP || globalThis.process?.env?.TMP || (typeof lo !== 'undefined' && lo.getenv && (lo.getenv('TEMP') || lo.getenv('TMP'))) || '/tmp');
export const type = () => platformUtil.isWin ? 'Windows_NT' : (osName === 'mac' ? 'Darwin' : 'Linux');
export const release = () => '10.0.0';
export const endianness = () => 'LE';
export const cpus = () => [{ model: 'cpu', speed: 2000 }];

const os = {
  platform,
  arch,
  homedir,
  tmpdir,
  type,
  release,
  endianness,
  cpus
};

export default os;
