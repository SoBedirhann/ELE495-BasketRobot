import {useCallback, useEffect, useRef, useState} from 'react';
import {RobotCommand, RobotMessage} from '../protocol';

export type ConnStatus = 'disconnected' | 'connecting' | 'connected' | 'error';

export interface LogEntry {
  id: number;
  dir: 'in' | 'out' | 'sys';
  text: string;
  ts: number;
}

const MAX_LOG = 60;
const RECONNECT_MS = 2500;

export function useRobotSocket() {
  const [status, setStatus] = useState<ConnStatus>('disconnected');
  const [lastMessage, setLastMessage] = useState<RobotMessage | null>(null);
  const [log, setLog] = useState<LogEntry[]>([]);

  const wsRef = useRef<WebSocket | null>(null);
  const urlRef = useRef<string>('');
  const wantOpenRef = useRef<boolean>(false);
  const reconnectRef = useRef<ReturnType<typeof setTimeout> | null>(null);
  const idRef = useRef(0);

  const addLog = useCallback((dir: LogEntry['dir'], text: string) => {
    idRef.current += 1;
    const entry: LogEntry = {id: idRef.current, dir, text, ts: Date.now()};
    setLog(prev => [entry, ...prev].slice(0, MAX_LOG));
  }, []);

  const clearReconnect = useCallback(() => {
    if (reconnectRef.current) {
      clearTimeout(reconnectRef.current);
      reconnectRef.current = null;
    }
  }, []);

  const open = useCallback(
    (url: string) => {
      // Varolan bağlantıyı kapat.
      if (wsRef.current) {
        try {
          wsRef.current.close();
        } catch {}
        wsRef.current = null;
      }

      setStatus('connecting');
      addLog('sys', `Bağlanıyor: ${url}`);

      let ws: WebSocket;
      try {
        ws = new WebSocket(url);
      } catch (e) {
        setStatus('error');
        addLog('sys', `Bağlantı kurulamadı: ${String(e)}`);
        return;
      }
      wsRef.current = ws;

      ws.onopen = () => {
        setStatus('connected');
        addLog('sys', 'Bağlantı kuruldu ✓');
      };

      ws.onmessage = ev => {
        const raw = typeof ev.data === 'string' ? ev.data : String(ev.data);
        addLog('in', raw);
        try {
          const parsed = JSON.parse(raw) as RobotMessage;
          setLastMessage(parsed);
        } catch {
          // JSON değilse ham metni sakla.
          setLastMessage({type: 'raw', text: raw});
        }
      };

      ws.onerror = () => {
        setStatus('error');
        addLog('sys', 'Bağlantı hatası');
      };

      ws.onclose = () => {
        wsRef.current = null;
        if (wantOpenRef.current) {
          setStatus('connecting');
          addLog('sys', `Bağlantı koptu, ${RECONNECT_MS / 1000}sn sonra tekrar denenecek`);
          clearReconnect();
          reconnectRef.current = setTimeout(() => {
            if (wantOpenRef.current) {
              open(urlRef.current);
            }
          }, RECONNECT_MS);
        } else {
          setStatus('disconnected');
          addLog('sys', 'Bağlantı kapatıldı');
        }
      };
    },
    [addLog, clearReconnect],
  );

  const connect = useCallback(
    (url: string) => {
      urlRef.current = url;
      wantOpenRef.current = true;
      clearReconnect();
      open(url);
    },
    [open, clearReconnect],
  );

  const disconnect = useCallback(() => {
    wantOpenRef.current = false;
    clearReconnect();
    if (wsRef.current) {
      try {
        wsRef.current.close();
      } catch {}
      wsRef.current = null;
    }
    setStatus('disconnected');
  }, [clearReconnect]);

  const send = useCallback(
    (command: RobotCommand): boolean => {
      const ws = wsRef.current;
      if (!ws || ws.readyState !== WebSocket.OPEN) {
        addLog('sys', 'Gönderilemedi: bağlı değil');
        return false;
      }
      const payload = JSON.stringify(command);
      ws.send(payload);
      addLog('out', payload);
      return true;
    },
    [addLog],
  );

  const clearLog = useCallback(() => setLog([]), []);

  // Bileşen kaldırıldığında temizle.
  useEffect(() => {
    return () => {
      wantOpenRef.current = false;
      clearReconnect();
      if (wsRef.current) {
        try {
          wsRef.current.close();
        } catch {}
      }
    };
  }, [clearReconnect]);

  return {status, lastMessage, log, connect, disconnect, send, clearLog};
}
