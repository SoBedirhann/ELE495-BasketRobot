/**
 * Basket Robot Kontrol — TOBB ETÜ Bitirme Projesi
 * ESP-WROOM-32 ile WebSocket üzerinden haberleşen kontrol arayüzü.
 *
 * @format
 */
import React from 'react';
import {StatusBar} from 'react-native';
import {SafeAreaProvider} from 'react-native-safe-area-context';
import ControlScreen from './src/screens/ControlScreen';
import {colors} from './src/theme';

function App(): React.JSX.Element {
  return (
    <SafeAreaProvider>
      <StatusBar barStyle="light-content" backgroundColor={colors.bg} />
      <ControlScreen />
    </SafeAreaProvider>
  );
}

export default App;
