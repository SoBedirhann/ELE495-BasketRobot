import React from 'react';
import {StyleSheet, Text, View} from 'react-native';
import {colors} from '../theme';

interface Props {
  size?: number;
}

/**
 * TOBB ETÜ amblemi — ek bağımlılık (react-native-svg vb.) gerektirmemesi için
 * core View/Text bileşenleriyle çizilmiş dairesel rozet.
 *
 * Gerçek/resmi logoyu kullanmak isterseniz: bir PNG dosyasını
 * src/assets/tobb-etu.png olarak ekleyin ve bu bileşeni
 * <Image source={require('../assets/tobb-etu.png')} /> ile değiştirin.
 */
export default function TobbLogo({size = 64}: Props) {
  return (
    <View
      style={[
        styles.ring,
        {width: size, height: size, borderRadius: size / 2, borderWidth: size * 0.06},
      ]}>
      <View
        style={[
          styles.inner,
          {
            width: size * 0.78,
            height: size * 0.78,
            borderRadius: (size * 0.78) / 2,
          },
        ]}>
        <Text style={[styles.tobb, {fontSize: size * 0.26}]}>TOBB</Text>
        <View style={[styles.divider, {width: size * 0.5}]} />
        <Text style={[styles.etu, {fontSize: size * 0.2}]}>ETÜ</Text>
      </View>
    </View>
  );
}

const styles = StyleSheet.create({
  ring: {
    borderColor: colors.accent,
    backgroundColor: colors.bgElevated,
    alignItems: 'center',
    justifyContent: 'center',
  },
  inner: {
    backgroundColor: colors.bg,
    alignItems: 'center',
    justifyContent: 'center',
  },
  tobb: {
    color: colors.text,
    fontWeight: '900',
    letterSpacing: 1,
  },
  divider: {
    height: 2,
    backgroundColor: colors.accent,
    marginVertical: 2,
  },
  etu: {
    color: colors.accent,
    fontWeight: '800',
    letterSpacing: 2,
  },
});
