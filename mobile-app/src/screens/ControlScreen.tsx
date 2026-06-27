import React, {useMemo, useState} from 'react';
import {
  Pressable,
  ScrollView,
  StyleSheet,
  Text,
  TextInput,
  View,
} from 'react-native';
import {SafeAreaView} from 'react-native-safe-area-context';
import ActionButton from '../components/ActionButton';
import TobbLogo from '../components/TobbLogo';
import {
  COMMANDS,
  describeState,
  RobotCommand,
  StatusMessage,
  Zone,
  ZONES,
} from '../protocol';
import {colors, radius, spacing} from '../theme';
import {ConnStatus, LogEntry, useRobotSocket} from '../ws/useRobotSocket';

const DEFAULT_URL = 'ws://192.168.4.1:81';

const statusMeta: Record<ConnStatus, {label: string; color: string}> = {
  disconnected: {label: 'Bağlı değil', color: colors.textMuted},
  connecting: {label: 'Bağlanıyor…', color: colors.warn},
  connected: {label: 'Bağlı', color: colors.success},
  error: {label: 'Hata', color: colors.danger},
};

export default function ControlScreen() {
  const {status, lastMessage, log, connect, disconnect, send, clearLog} =
    useRobotSocket();
  const [url, setUrl] = useState(DEFAULT_URL);
  const [selectedZone, setSelectedZone] = useState<Zone | null>(null);

  const connected = status === 'connected';
  const meta = statusMeta[status];

  const robotStatus = useMemo<StatusMessage | null>(() => {
    if (lastMessage && lastMessage.type === 'status') {
      return lastMessage as StatusMessage;
    }
    return null;
  }, [lastMessage]);

  const onToggleConnect = () => {
    if (status === 'disconnected' || status === 'error') {
      connect(url.trim());
    } else {
      disconnect();
    }
  };

  const onCommand = (command: RobotCommand) => {
    send(command);
  };

  const onSelectZone = (zone: Zone) => {
    setSelectedZone(zone);
    send({cmd: 'goto', zone});
  };

  return (
    <SafeAreaView style={styles.safe} edges={['top', 'bottom']}>
      <ScrollView
        contentContainerStyle={styles.content}
        keyboardShouldPersistTaps="handled">
        {/* Başlık */}
        <View style={styles.header}>
          <TobbLogo size={62} />
          <View style={styles.headerText}>
            <Text style={styles.title}>Basket Robot Kontrol</Text>
            <Text style={styles.subtitle}>TOBB ETÜ · Bitirme Projesi</Text>
          </View>
        </View>

        {/* Bağlantı kartı */}
        <View style={styles.card}>
          <View style={styles.rowBetween}>
            <Text style={styles.cardTitle}>Bağlantı</Text>
            <View style={styles.statusRow}>
              <View style={[styles.dot, {backgroundColor: meta.color}]} />
              <Text style={[styles.statusText, {color: meta.color}]}>
                {meta.label}
              </Text>
            </View>
          </View>

          <Text style={styles.inputLabel}>ESP32 WebSocket adresi</Text>
          <TextInput
            value={url}
            onChangeText={setUrl}
            editable={status === 'disconnected' || status === 'error'}
            autoCapitalize="none"
            autoCorrect={false}
            placeholder="ws://192.168.4.1:81"
            placeholderTextColor={colors.textMuted}
            style={styles.input}
          />

          <ActionButton
            label={connected || status === 'connecting' ? 'Bağlantıyı Kes' : 'Bağlan'}
            variant={connected || status === 'connecting' ? 'danger' : 'primary'}
            onPress={onToggleConnect}
            style={{marginTop: spacing.md}}
          />
        </View>

        {/* Robot durumu */}
        <View style={styles.card}>
          <Text style={styles.cardTitle}>Robot Durumu</Text>
          <View style={styles.statusGrid}>
            <View style={styles.statusItem}>
              <Text style={styles.statusKey}>Durum</Text>
              <Text style={styles.statusValue}>
                {describeState(robotStatus?.state)}
              </Text>
            </View>
            <View style={styles.statusItem}>
              <Text style={styles.statusKey}>Alan</Text>
              <Text style={styles.statusValue}>
                {robotStatus?.zone === '2pt'
                  ? '2 Puan'
                  : robotStatus?.zone === '3pt'
                  ? '3 Puan'
                  : '—'}
              </Text>
            </View>
            <View style={styles.statusItem}>
              <Text style={styles.statusKey}>Batarya</Text>
              <Text style={styles.statusValue}>
                {robotStatus?.battery != null ? `%${robotStatus.battery}` : '—'}
              </Text>
            </View>
          </View>
          {!!robotStatus?.message && (
            <Text style={styles.statusMessage}>{robotStatus.message}</Text>
          )}
        </View>

        {/* Hedef alan seçimi */}
        <View style={styles.card}>
          <Text style={styles.cardTitle}>Hedef Alan</Text>
          <View style={styles.zoneRow}>
            {ZONES.map(z => {
              const active = selectedZone === z.key;
              return (
                <Pressable
                  key={z.key}
                  disabled={!connected}
                  onPress={() => onSelectZone(z.key)}
                  android_ripple={{color: '#ffffff22'}}
                  style={[
                    styles.zoneCard,
                    active && styles.zoneCardActive,
                    !connected && styles.disabled,
                  ]}>
                  <Text style={[styles.zoneBadge, active && styles.zoneBadgeActive]}>
                    {z.key === '2pt' ? '2' : '3'}
                  </Text>
                  <Text style={styles.zoneLabel}>{z.label}</Text>
                  <Text style={styles.zoneSub}>{z.sub}</Text>
                </Pressable>
              );
            })}
          </View>
        </View>

        {/* Komutlar */}
        <View style={styles.card}>
          <Text style={styles.cardTitle}>Komutlar</Text>
          <View style={styles.cmdGrid}>
            {COMMANDS.map(c => (
              <ActionButton
                key={c.key}
                label={c.label}
                variant={c.variant}
                disabled={!connected}
                onPress={() => onCommand(c.command)}
                style={styles.cmdBtn}
              />
            ))}
          </View>
        </View>

        {/* Mesaj günlüğü */}
        <View style={styles.card}>
          <View style={styles.rowBetween}>
            <Text style={styles.cardTitle}>Mesaj Günlüğü</Text>
            <Pressable onPress={clearLog} hitSlop={8}>
              <Text style={styles.clearText}>Temizle</Text>
            </Pressable>
          </View>
          {log.length === 0 ? (
            <Text style={styles.logEmpty}>Henüz mesaj yok.</Text>
          ) : (
            log.map((entry: LogEntry) => (
              <View key={entry.id} style={styles.logRow}>
                <Text style={[styles.logTag, tagStyle(entry.dir)]}>
                  {entry.dir === 'out' ? '→' : entry.dir === 'in' ? '←' : '•'}
                </Text>
                <Text style={styles.logText} numberOfLines={2}>
                  {entry.text}
                </Text>
              </View>
            ))
          )}
        </View>

        <Text style={styles.footer}>TOBB Ekonomi ve Teknoloji Üniversitesi</Text>
      </ScrollView>
    </SafeAreaView>
  );
}

function tagStyle(dir: LogEntry['dir']) {
  if (dir === 'out') {
    return {color: colors.accent};
  }
  if (dir === 'in') {
    return {color: colors.success};
  }
  return {color: colors.textMuted};
}

const styles = StyleSheet.create({
  safe: {flex: 1, backgroundColor: colors.bg},
  content: {padding: spacing.lg, paddingBottom: spacing.xl * 2},
  header: {
    flexDirection: 'row',
    alignItems: 'center',
    marginBottom: spacing.lg,
  },
  headerText: {marginLeft: spacing.md, flex: 1},
  title: {color: colors.text, fontSize: 22, fontWeight: '900'},
  subtitle: {color: colors.accent, fontSize: 13, fontWeight: '600', marginTop: 2},
  card: {
    backgroundColor: colors.card,
    borderRadius: radius.lg,
    padding: spacing.lg,
    marginBottom: spacing.lg,
    borderWidth: 1,
    borderColor: colors.border,
  },
  cardTitle: {color: colors.text, fontSize: 16, fontWeight: '800', marginBottom: spacing.sm},
  rowBetween: {
    flexDirection: 'row',
    alignItems: 'center',
    justifyContent: 'space-between',
  },
  statusRow: {flexDirection: 'row', alignItems: 'center'},
  dot: {width: 10, height: 10, borderRadius: 5, marginRight: 6},
  statusText: {fontSize: 13, fontWeight: '700'},
  inputLabel: {color: colors.textMuted, fontSize: 12, marginBottom: 6, marginTop: spacing.sm},
  input: {
    backgroundColor: colors.bgElevated,
    borderRadius: radius.md,
    borderWidth: 1,
    borderColor: colors.border,
    color: colors.text,
    paddingHorizontal: spacing.md,
    paddingVertical: 12,
    fontSize: 15,
  },
  statusGrid: {flexDirection: 'row', justifyContent: 'space-between', marginTop: 4},
  statusItem: {flex: 1},
  statusKey: {color: colors.textMuted, fontSize: 12, marginBottom: 4},
  statusValue: {color: colors.text, fontSize: 16, fontWeight: '800'},
  statusMessage: {color: colors.textMuted, fontSize: 13, marginTop: spacing.sm, fontStyle: 'italic'},
  zoneRow: {flexDirection: 'row', gap: spacing.md},
  zoneCard: {
    flex: 1,
    backgroundColor: colors.bgElevated,
    borderRadius: radius.md,
    borderWidth: 2,
    borderColor: colors.border,
    padding: spacing.md,
    alignItems: 'flex-start',
  },
  zoneCardActive: {borderColor: colors.accent, backgroundColor: colors.primaryDark},
  zoneBadge: {
    color: colors.bg,
    backgroundColor: colors.textMuted,
    width: 34,
    height: 34,
    borderRadius: 17,
    textAlign: 'center',
    textAlignVertical: 'center',
    fontWeight: '900',
    fontSize: 18,
    overflow: 'hidden',
    marginBottom: spacing.sm,
  },
  zoneBadgeActive: {backgroundColor: colors.accent},
  zoneLabel: {color: colors.text, fontSize: 15, fontWeight: '800'},
  zoneSub: {color: colors.textMuted, fontSize: 12, marginTop: 2},
  cmdGrid: {
    flexDirection: 'row',
    flexWrap: 'wrap',
    gap: spacing.md,
  },
  cmdBtn: {flexGrow: 1, flexBasis: '45%'},
  clearText: {color: colors.accent, fontSize: 13, fontWeight: '700'},
  logEmpty: {color: colors.textMuted, fontSize: 13, paddingVertical: spacing.sm},
  logRow: {flexDirection: 'row', alignItems: 'flex-start', paddingVertical: 4},
  logTag: {width: 18, fontSize: 14, fontWeight: '900'},
  logText: {flex: 1, color: colors.textMuted, fontSize: 12, fontFamily: 'monospace'},
  disabled: {opacity: 0.4},
  footer: {
    color: colors.textMuted,
    fontSize: 12,
    textAlign: 'center',
    marginTop: spacing.sm,
  },
});
