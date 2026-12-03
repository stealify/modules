declare module process {
    export const getPid: () => number;
    export const getEnv: (key: string) => string | undefined;
    export const argv: string[];
    export const cwd: () => string;
    export const exit: (code?: number) => void;
    export const cwd: () => string;
    export const chdir: (directory: string) => void;
    export const arch: string;
    export const platform: string;
    export const version: string;
    export const versions: NodeJS.ProcessVersions;
    export const env: NodeJS.ProcessEnv;
}

declare module global {
    export const process: typeof process;
    export const global: typeof global;
}