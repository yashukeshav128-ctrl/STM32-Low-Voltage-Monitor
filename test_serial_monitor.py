import unittest
from serial_monitor import display_data


class TestSerialMonitor(unittest.TestCase):
    def test_valid_serial_data(self):
        data = (
            "STATUS: OK | ERRORS: 0 | "
            "CH1: 1200 mV | CH2: 1500 mV | "
            "CH3: 1800 mV | CH4: 2100 mV"
        )

        # Verify that valid data is accepted without errors.
        self.assertIsNone(display_data(data))

    def test_adc_error_status(self):
        data = (
            "STATUS: ADC_ERROR | ERRORS: 1 | "
            "CH1: 0 mV | CH2: 0 mV | "
            "CH3: 0 mV | CH4: 0 mV"
        )

        self.assertIsNone(display_data(data))

    def test_invalid_serial_data(self):
        data = "INVALID DATA"

        self.assertIsNone(display_data(data))


if __name__ == "__main__":
    unittest.main()
