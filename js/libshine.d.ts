export type Data = Int16Array | Float32Array;
export declare enum StereoMode {
  STEREO = 0,
  JOINT_STEREO = 1,
  DUAL_CHANNEL = 2,
  MONO = 3,
}
export class Shine {
  static initialized: Promise<void>;
  static checkConfig(samplerate: number, bitrate: number): boolean;
  /** quality: 1 (default) runs the psychoacoustic model, 0 runs none.
   * resample: encode at the rate the model recommends, lower than the input's
   * at low bitrates; false (default) keeps the input's. */
  constructor(args: {
    samplerate: number;
    bitrate: number;
    channels: number;
    stereoMode?: StereoMode;
    quality?: number;
    resample?: boolean;
  });
  /** The samplerate of the encoded stream. */
  readonly samplerate: number;
  encode(data: Data[]): Uint8Array;
  close(): Uint8Array;
}
