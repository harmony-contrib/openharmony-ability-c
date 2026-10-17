export interface SdlStats {
  frames: number;
  interactions: number;
  failures: number;
  width: number;
  height: number;
  running: boolean;
  paused: boolean;
}

export const getSdlStats: () => SdlStats;
