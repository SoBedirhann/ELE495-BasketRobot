import React from 'react';
import {Pressable, StyleSheet, Text, ViewStyle} from 'react-native';
import {colors, radius} from '../theme';

type Variant = 'primary' | 'accent' | 'danger' | 'neutral';

interface Props {
  label: string;
  onPress: () => void;
  variant?: Variant;
  disabled?: boolean;
  style?: ViewStyle;
}

const bgFor: Record<Variant, string> = {
  primary: colors.primary,
  accent: colors.accent,
  danger: colors.danger,
  neutral: colors.cardAlt,
};

const fgFor: Record<Variant, string> = {
  primary: colors.text,
  accent: '#1A1300',
  danger: colors.text,
  neutral: colors.text,
};

export default function ActionButton({
  label,
  onPress,
  variant = 'primary',
  disabled = false,
  style,
}: Props) {
  return (
    <Pressable
      onPress={onPress}
      disabled={disabled}
      android_ripple={{color: '#ffffff22'}}
      style={({pressed}) => [
        styles.btn,
        {backgroundColor: bgFor[variant]},
        pressed && styles.pressed,
        disabled && styles.disabled,
        style,
      ]}>
      <Text style={[styles.label, {color: fgFor[variant]}]} numberOfLines={1}>
        {label}
      </Text>
    </Pressable>
  );
}

const styles = StyleSheet.create({
  btn: {
    borderRadius: radius.md,
    paddingVertical: 16,
    paddingHorizontal: 12,
    alignItems: 'center',
    justifyContent: 'center',
    minHeight: 56,
  },
  pressed: {
    opacity: 0.8,
    transform: [{scale: 0.98}],
  },
  disabled: {
    opacity: 0.4,
  },
  label: {
    fontSize: 16,
    fontWeight: '800',
    letterSpacing: 0.3,
  },
});
