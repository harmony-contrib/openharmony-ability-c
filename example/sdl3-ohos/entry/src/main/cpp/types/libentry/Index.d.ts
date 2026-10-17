export const add: (a: number, b: number) => number;
import { window } from "@kit.ArkUI";
import { inputMethod } from "@kit.IMEKit";
import { UIAbility, abilityAccessCtrl } from "@kit.AbilityKit";
import { i18n } from "@kit.LocalizationKit";
export interface SdlPointer {
  isPointerVisibleSync: () => boolean;
  setPointerVisibleSync: (visible: boolean) => void;
}
export const configureSdl: (
  ability: UIAbility,
  manager: abilityAccessCtrl.AtManager,
  system: typeof i18n.System,
  cursor: SdlPointer,
  ime: inputMethod.InputMethodController,
  mainWindow: window.Window,
) => void;
export const tickSdl: () => void;
export const startTextInput: () => void;
export const getSampleName: () => string;
