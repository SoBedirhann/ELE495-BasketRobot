/**
 * RN <-> ESP-WROOM-32 WebSocket protokolü.
 *
 * Tüm mesajlar JSON. Uygulamadan robota giden mesajlar `cmd` alanı taşır,
 * robottan uygulamaya gelen mesajlar `type` alanı taşır.
 *
 * Uygulama -> Robot:
 *   { "cmd": "start" }                  // başlat
 *   { "cmd": "advance" }                // ilerle
 *   { "cmd": "shoot" }                  // atış yap
 *   { "cmd": "stop" }                   // durdur
 *   { "cmd": "finish" }                 // bitir
 *   { "cmd": "goto", "zone": "2pt" }    // 2 puanlık alana git
 *   { "cmd": "goto", "zone": "3pt" }    // 3 puanlık alana git
 *
 * Robot -> Uygulama (tek mesaj — ack + status birleşik):
 *   { "type": "status", "state": "moving", "ack": "advance",
 *     "zone": "2pt", "battery": 85, "message": "Ilerliyor" }
 */

export type Zone = '2pt' | '3pt';

export type RobotCommand =
  | {cmd: 'start'}
  | {cmd: 'advance'}
  | {cmd: 'shoot'}
  | {cmd: 'stop'}
  | {cmd: 'finish'}
  | {cmd: 'goto'; zone: Zone};

export type RobotState =
  | 'idle'
  | 'ready'
  | 'moving'
  | 'aiming'
  | 'shooting'
  | 'stopped'
  | 'finished'
  | string;

export interface StatusMessage {
  type: 'status';
  state?: RobotState;
  ack?: string;
  zone?: Zone;
  battery?: number;
  message?: string;
}

export type RobotMessage = StatusMessage | {type: string; [k: string]: unknown};

// Komut tanımları (UI butonları bu listeden üretilir).
export interface CommandDef {
  key: string;
  label: string;
  command: RobotCommand;
  variant: 'primary' | 'accent' | 'danger' | 'neutral';
}

export const COMMANDS: CommandDef[] = [
  {key: 'start', label: 'Başlat', command: {cmd: 'start'}, variant: 'primary'},
  {key: 'advance', label: 'İlerle', command: {cmd: 'advance'}, variant: 'neutral'},
  {key: 'shoot', label: 'Atış Yap', command: {cmd: 'shoot'}, variant: 'accent'},
  {key: 'stop', label: 'Durdur', command: {cmd: 'stop'}, variant: 'danger'},
  {key: 'finish', label: 'Bitir', command: {cmd: 'finish'}, variant: 'neutral'},
];

export const ZONES: {key: Zone; label: string; sub: string}[] = [
  {key: '2pt', label: '2 Puanlık Alan', sub: 'Yakın atış pozisyonu'},
  {key: '3pt', label: '3 Puanlık Alan', sub: 'Uzak atış pozisyonu'},
];

export function describeState(state?: RobotState): string {
  switch (state) {
    case 'idle':
      return 'Bekliyor';
    case 'ready':
      return 'Hazır';
    case 'moving':
      return 'İlerliyor';
    case 'aiming':
      return 'Nişan alıyor';
    case 'shooting':
      return 'Atış yapıyor';
    case 'stopped':
      return 'Durduruldu';
    case 'finished':
      return 'Tamamlandı';
    default:
      return state ? String(state) : 'Bilinmiyor';
  }
}
