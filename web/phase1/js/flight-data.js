const sampleFields = ['timestamp', 'latitude', 'longitude', 'altitude', 'qw', 'qx', 'qy', 'qz'];

// Replay and live input share the recording's units and body-to-ENU attitude.
export function validateFlightSample(record, previous = -Infinity, index = 0) {
  if (!record || !sampleFields.every(field => Number.isFinite(record[field]))) {
    throw new Error(`Sample ${index} has invalid numeric fields.`);
  }
  if (record.timestamp < 0 || record.timestamp <= previous) {
    throw new Error(`Sample ${index} has invalid timestamp order.`);
  }
  if (Math.abs(record.latitude) > 90 || Math.abs(record.longitude) > 180) {
    throw new Error(`Sample ${index} has invalid coordinates.`);
  }
  const quaternionLength = Math.hypot(record.qx, record.qy, record.qz, record.qw);
  if (Math.abs(quaternionLength - 1) > 0.01) {
    throw new Error(`Sample ${index} has an invalid quaternion.`);
  }
  return Object.freeze(Object.fromEntries(sampleFields.map(field => [field, record[field]])));
}

export function validateFlightData(records) {
  if (!Array.isArray(records) || !records.length) throw new Error('Recording must contain samples.');
  let previous = -Infinity;
  return records.map((record, index) => {
    const sample = validateFlightSample(record, previous, index);
    previous = sample.timestamp;
    return sample;
  });
}
export async function loadFlightData(url) {
  const response = await fetch(url);
  if (!response.ok) throw new Error(`Recording request failed (${response.status}).`);
  return validateFlightData(await response.json());
}
